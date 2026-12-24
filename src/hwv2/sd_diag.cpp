// HWV2's card, diagnostics for the board bridge (proposition 21, 2026-12-04: writes fail with EIO after ~32 KB). Arduino's SD_MMC keeps
// its sdmmc_card_t private: reached here only, to send CMD13 (the card's status register) and to time a raw write of a sector's own content.
#if defined(GRVEP_HWV2) && defined(ESP_PLATFORM) && !defined(SIMULATOR)
#include <SD_MMC.h>
#include <driver/sdmmc_host.h>
#include <driver/gpio.h>
#include <sdmmc_cmd.h>
#include <esp_heap_caps.h>
#include "HWConfig.h"
#include "ff.h"
#include <stdio.h>

namespace {
struct Peek : fs::SDMMCFS {   // (a protected member reached through a derived class)
    static sdmmc_card_t* card() { return static_cast<Peek&>(static_cast<fs::SDMMCFS&>(SD_MMC))._card; }
};
}

// The card's status register (R1: bit 26 WP_VIOLATION, 25 LOCK, 19 ERROR, 22 CC_ERROR, 21 CARD_ECC_FAILED, 12..9 the state, 8 READY_FOR_DATA), or
// the transaction's error as a negative number.
long grvSdStatus() {
    sdmmc_card_t* card = Peek::card();
    if (!card) return -1;
    sdmmc_command_t cmd = {};
    cmd.opcode = 13;   // SEND_STATUS
    cmd.arg = (uint32_t)card->rca << 16;
    cmd.flags = SCF_CMD_AC | SCF_RSP_R1;
    cmd.timeout_ms = 200;   // (0 = no wait at all: every call timed out, the card answering just after)
    const esp_err_t e = card->host.do_transaction(card->host.slot, &cmd);
    return e != ESP_OK ? -(long)e : (long)cmd.response[0];
}
// A raw sector read and written back unchanged (its content stays the same): the driver's own error code (0 = written).
long grvSdRewrite(uint32_t sector) {
    sdmmc_card_t* card = Peek::card();
    if (!card) return -1;
    uint8_t* b = (uint8_t*)heap_caps_aligned_alloc(64, 512, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    if (!b) return -2;
    esp_err_t e = sdmmc_read_sectors(card, b, sector, 1);
    if (e == ESP_OK) e = sdmmc_write_sectors(card, b, sector, 1);
    heap_caps_free(b);
    return (long)e;
}
// The internal pull-ups on CMD and D0..D3 (the friend's firmware sets SDMMC_SLOT_FLAG_INTERNAL_PULLUP; Arduino's SD_MMC does not).
void grvSdPullups() {
    const int pins[5] = {SD_CMD, SD_D0, SD_D1, SD_D2, SD_D3};
    for (int p : pins) gpio_pullup_en((gpio_num_t)p);
}
// FatFs itself (no VFS): the volume (type 3 FAT32 / 4 exFAT, sectors per cluster, clusters, FSINFO's free count and last cluster), then
// f_getfree (a full FAT scan when FSINFO is not trusted) and a 256 KB write to /grvsmp/w2.bin (removed after): each FRESULT.
void grvSdFatDiag(char* out, size_t n) {
    FATFS* fs = nullptr; DWORD fre = 0;
    const FRESULT g = f_getfree("0:", &fre, &fs);
    FIL* fil = (FIL*)heap_caps_malloc(sizeof(FIL), MALLOC_CAP_INTERNAL);
    uint8_t* b = (uint8_t*)heap_caps_aligned_alloc(64, 4096, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    FRESULT o = FR_INT_ERR, w = FR_OK; int blk = -1;
    if (fil && b) {
        memset(b, 0x55, 4096);
        o = f_open(fil, "0:/grvsmp/w2.bin", FA_WRITE | FA_CREATE_ALWAYS);
        if (o == FR_OK) {
            for (int k = 0; k < 64; k++) { UINT bw = 0; w = f_write(fil, b, 4096, &bw); if (w != FR_OK || bw != 4096) { blk = k; if (w == FR_OK) w = FR_DENIED; break; } }
            f_close(fil);
            f_unlink("0:/grvsmp/w2.bin");
        }
    }
    heap_caps_free(fil); heap_caps_free(b);
    snprintf(out, n, "getfree=%d free=%lu type=%d csize=%u nfat=%lu fsinfo_free=%lu last=%lu open=%d write=%d at=%d",
             (int)g, (unsigned long)fre, fs ? fs->fs_type : -1, fs ? (unsigned)fs->csize : 0, fs ? (unsigned long)fs->n_fatent : 0,
             fs ? (unsigned long)fs->free_clst : 0, fs ? (unsigned long)fs->last_clst : 0, (int)o, (int)w, blk);
}
// The whole first FAT read (read only), its invalid entries counted: 1 (FatFs's internal error), a pointer past the volume, and where
// they are; then the same for the second FAT's differences from the first (sampled: every 64th sector).
void grvSdFatScan(char* out, size_t n) {
    FATFS* fs = nullptr; DWORD fre = 0;
    if (f_getfree("0:", &fre, &fs) != FR_OK || !fs || fs->fs_type != FS_FAT32) { snprintf(out, n, "not FAT32"); return; }
    sdmmc_card_t* card = Peek::card();
    uint32_t* b = (uint32_t*)heap_caps_aligned_alloc(64, 4096, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    uint32_t* b2 = (uint32_t*)heap_caps_aligned_alloc(64, 512, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    if (!card || !b || !b2) { heap_caps_free(b); heap_caps_free(b2); snprintf(out, n, "no memory"); return; }
    const uint32_t ents = fs->n_fatent, secs = (ents + 127) / 128;
    uint32_t ones = 0, past = 0, freeN = 0, first = 0, last = 0, rdErr = 0, diff = 0;
    char ex[96] = {}; int exN = 0;
    for (uint32_t sct = 0; sct < secs; sct += 8) {
        const uint32_t cnt = secs - sct < 8 ? secs - sct : 8;
        if (sdmmc_read_sectors(card, b, fs->fatbase + sct, cnt) != ESP_OK) { rdErr++; continue; }
        for (uint32_t i = 0; i < cnt * 128; i++) {
            const uint32_t cl = sct * 128 + i;
            if (cl < 2 || cl >= ents) continue;
            const uint32_t v = b[i] & 0x0FFFFFFF;
            if (v == 0) { freeN++; continue; }
            const bool bad = v == 1 || (v >= ents && v < 0x0FFFFFF7);
            if (bad) { if (v == 1) ones++; else past++; if (!first) first = cl; last = cl;
                       if (exN < 6) { const size_t l = strlen(ex); snprintf(ex + l, sizeof ex - l, " %lu:%08lx", (unsigned long)cl, (unsigned long)b[i]); exN++; } }
        }
        if ((sct & 63) == 0 && fs->n_fats > 1 && sdmmc_read_sectors(card, b2, fs->fatbase + fs->fsize + sct, 1) == ESP_OK && memcmp(b, b2, 512)) diff++;
    }
    heap_caps_free(b); heap_caps_free(b2);
    snprintf(out, n, "clusters=%lu free=%lu (fsinfo %lu) bad1=%lu badptr=%lu first=%lu last=%lu readerr=%lu fats=%u fat2diff=%lu ex=%s",
             (unsigned long)ents, (unsigned long)freeN, (unsigned long)fre, (unsigned long)ones, (unsigned long)past, (unsigned long)first,
             (unsigned long)last, (unsigned long)rdErr, (unsigned)fs->n_fats, (unsigned long)diff, ex);
}
// The same 8 sectors read `reps` times (from the first FAT + `fatOff` sectors, read only): the reads that differ from the first one, the bits
// that differ in all, the reads that failed, the card's clock.
void grvSdStable(uint32_t fatOff, int reps, char* out, size_t n) {
    FATFS* fs = nullptr; DWORD fre = 0;
    sdmmc_card_t* card = Peek::card();
    if (!card || f_getfree("0:", &fre, &fs) != FR_OK || !fs) { snprintf(out, n, "no card"); return; }
    uint8_t* ref = (uint8_t*)heap_caps_aligned_alloc(64, 4096, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    uint8_t* b = (uint8_t*)heap_caps_aligned_alloc(64, 4096, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    if (!ref || !b) { heap_caps_free(ref); heap_caps_free(b); snprintf(out, n, "no memory"); return; }
    const uint32_t sec = fs->fatbase + fatOff;
    int bad = 0, err = 0; uint32_t bits = 0;
    if (sdmmc_read_sectors(card, ref, sec, 8) != ESP_OK) err++;
    for (int r = 0; r < reps; r++) {
        if (sdmmc_read_sectors(card, b, sec, 8) != ESP_OK) { err++; continue; }
        uint32_t d = 0;
        for (int i = 0; i < 4096; i++) d += __builtin_popcount(ref[i] ^ b[i]);
        if (d) { bad++; bits += d; }
    }
    heap_caps_free(ref); heap_caps_free(b);
    snprintf(out, n, "reads=%d differ=%d bits=%lu errors=%d khz=%d width=%d", reps, bad, (unsigned long)bits, err, card->real_freq_khz, card->log_bus_width);
}
// MODE_USB's fast path (2026-12-23, the owner: "accélère le mode USB"): a run of whole sectors in one multi-block command (CMD18 / CMD25)
// instead of a command per sector; the driver bounces a buffer that is not DMA-capable itself. True = done.
bool grvSdReadSectors(void* buf, uint32_t sector, uint32_t count) {
    sdmmc_card_t* card = Peek::card();
    return card && sdmmc_read_sectors(card, buf, sector, count) == ESP_OK;
}
bool grvSdWriteSectors(const void* buf, uint32_t sector, uint32_t count) {
    sdmmc_card_t* card = Peek::card();
    return card && sdmmc_write_sectors(card, buf, sector, count) == ESP_OK;
}
uint32_t grvSdCardSectors() { return Peek::card() ? (uint32_t)Peek::card()->csd.capacity : 0; }
#endif
