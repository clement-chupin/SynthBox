// HWV2 under GrvEP, the part shared by the board and the simulator (phase 1b of structure/HWV2_PLAN.md): how the board's inputs map onto
// GrvEP's virtual 5 x 8 key grid, 4 buttons and 7 pots (include/board_hwv2.h has the table). The board's scan task
// (src/hwv2/board_hwv2.cpp) and the simulator's window / test runner (simulator/sim_hwv2.cpp) both feed it through hwv2In*(); main.cpp
// reads it through keyboard.h's queue and board_hwv2.h's getters. Nothing here touches the hardware.
#ifdef GRVEP_HWV2
#include <Arduino.h>
#include <atomic>
#include <string.h>
#include "HWConfig.h"
#include "keyboard.h"
#include "board_hwv2.h"
#include "NoteMap.h"
extern NoteMap noteMap;   // main.cpp: the keyboard's scale (its row step, below)

bool keyState[KBD_ROWS][KBD_COLS];

namespace {
// ---- the event queue (keyboard.cpp's: one producer, the scan task / the simulator's window; one consumer, loop()) ----
KeyEvent queue[KEY_QUEUE_SIZE];
volatile uint8_t qHead = 0, qTail = 0;
NoteKeyCallback noteCb = nullptr;

void enqueue(uint8_t r, uint8_t c, bool down) {
    const uint8_t next = (uint8_t)((qHead + 1) % KEY_QUEUE_SIZE);
    if (next == qTail) return;
    queue[qHead] = {r, c, down};
    qHead = next;
}

// The old board's 4 buttons are row 4, columns 7..4 (B1..B4: NoteMap's menu keys, handleButton()'s rawBtn = col - 4, phys = 3 - rawBtn).
const uint8_t kButtonCol[4] = {7, 6, 5, 4};    // PLAY = B1, B1 = B2, B2 = B3 (FX), B3 = B4

// ---- the page: which half of the virtual grid the 4 x 4 shows, and how (the layout, set per mode by main.cpp) ----
volatile int page = 0;
volatile int layout = HWV2_LAYOUT_COLS;
uint8_t heldRow[4][4], heldCol[4][4];           // the grid key a held 4 x 4 key pressed (its release goes there, whatever the page is now)
bool padDown[4][4];
volatile bool fnHeld[4];
volatile bool btnHeld[4];                       // PLAY, B1, B2, B3 (the INPUT mode shows them)
std::atomic<int> quickPressed{0};               // B1..B3 pressed since hwv2QuickTake() (bit b)
volatile int encTotal[2];                       // the encoders' detents since boot (the INPUT mode)

std::atomic<int> encDetents[2];
volatile bool encPush[2];
volatile bool joyPush = false;
volatile float knobPos[HWV2_KNOBS];
volatile int joyRaw[2] = {2048, 2048};
volatile uint16_t battRaw = 0, battMv = 0;
}  // namespace

void hwv2SetKey(uint8_t r, uint8_t c, bool down) {
    if (r >= KBD_ROWS || c >= KBD_COLS || keyState[r][c] == down) return;
    keyState[r][c] = down;
    enqueue(r, c, down);
    if (noteCb && r < KBD_NOTE_ROWS) noteCb(r, c, down);
}

// ---- inputs ----
void hwv2InPad(int row, int col, bool down) {
    if (row < 0 || row > 3 || col < 0 || col > 3 || padDown[row][col] == down) return;
    padDown[row][col] = down;
    if (down) {
        int vr, vc;
        hwv2PadToGrid(page, layout, row, col, &vr, &vc);
        heldRow[row][col] = (uint8_t)vr;
        heldCol[row][col] = (uint8_t)vc;
    }
    hwv2SetKey(heldRow[row][col], heldCol[row][col], down);
}

// The layouts (board_hwv2.h). The grid's columns run right to left (the first board's column 7 is its leftmost key: a sequencer's step 1,
// the lowest notes), its row 3 is the top one; the 4 x 4's (row, col) run from its top-left key. COLS: page A shows grid columns 7..4 (the
// first board's left half), page B 3..0, all 4 rows. FOLD: page A shows grid rows 3 and 2, page B rows 1 and 0, each grid row of 8 on two
// rows of the 4 x 4 (its left half, then its right half): a sequencer's 16 steps in reading order on page A, its pads on page B.
// NOTES (the owner, 2026-11-29: "rangées en quartes + F3/F4 octave"): the key r, c plays note index (3 - r) * 5 + c of NoteMap's order
// (the grid's column 7 from its row 0 up, then column 6...): left to right a step, a row up a fourth (5 steps: chromatic, a fourth), as a
// bass's strings; 19 notes, from the bottom-left key. One page.
// With a scale (2026-12-07, the owner: "choisir un scaling pour mon clavier"; the GAMME panel), the keys play its degrees: a row up is
// still about a fourth, in degrees (3 of a 7-note scale, 2 of a 5- or 6-note one), so a note can sit on two keys (the end of a row and
// the start of the next, as on the scale grids of the Push or the Launchpad); hwv2GridToPad() shows its LED on the first one, the LED
// pass copies it to the other (hwv2NotesDupLeds()).
// The NOTES layout's rows: chromatic, a fourth apart (the owner's choice, 2026-11-29); a scale, each row goes on from the one below (4
// degrees a row: the 16 keys are 16 different notes of the scale, over as many octaves as it takes; 2026-12-07, the owner: "je veux
// que les 16 touches correspondent à une note différente de la gamme, et ce sur plusieurs octaves si nécessaire").
int hwv2NotesStride() { return scaleSizeOf(noteMap.getScale()) >= 12 ? 5 : 4; }
static inline int notesIdx(int r, int c) { return (3 - r) * hwv2NotesStride() + c; }
void hwv2PadToGrid(int pg, int lay, int r, int c, int* vr, int* vc) {
    if (lay == HWV2_LAYOUT_NOTES) { const int i = notesIdx(r, c); *vr = i % KBD_NOTE_ROWS; *vc = KBD_COLS - 1 - i / KBD_NOTE_ROWS; return; }
    // FOLD (the owner, 2026-11-30: "je n'aime pas avoir l'entièreté du séquenceur sur les 16 touches [...] accéder aux différents drums"):
    // the top two rows = 8 steps, grid row 3 (steps 1-8; page bit 1: row 2, steps 9-16), the bottom two = grid row 0 (the 8 pads /
    // parts; page bit 2: row 1, their 2nd function) (2026-11-30, the owner: "inverse le haut et le bas entre les drums et la séquence")
    if (lay == HWV2_LAYOUT_FOLD) {
        if (r < 2) { *vr = (pg & 1) ? 2 : 3; *vc = KBD_COLS - 1 - (r * 4 + c); }
        else       { *vr = (pg & 2) ? 1 : 0; *vc = KBD_COLS - 1 - ((r - 2) * 4 + c); }
    }
    else                         { *vr = KBD_NOTE_ROWS - 1 - r; *vc = KBD_COLS - 1 - ((pg & 1) * 4 + c); }
}
bool hwv2GridToPad(int vr, int vc, int* r, int* c) {
    if (vr < 0 || vr >= KBD_NOTE_ROWS || vc < 0 || vc >= KBD_COLS) return false;
    const int k = KBD_COLS - 1 - vc;            // 0 = the leftmost key
    if (layout == HWV2_LAYOUT_NOTES) {
        const int i = k * KBD_NOTE_ROWS + vr, st = hwv2NotesStride();
        for (int q = 3; q >= 0; q--) {   // the highest row that has it (the leftmost key of its row)
            const int cc = i - q * st;
            if (cc >= 0 && cc <= 3) { *r = 3 - q; *c = cc; return true; }
        }
        return false;
    }
    if (layout == HWV2_LAYOUT_FOLD) {
        if (vr >= 2) { if ((vr == 2) != ((page & 1) != 0)) return false; *r = k / 4; }
        else         { if ((vr == 1) != ((page & 2) != 0)) return false; *r = 2 + k / 4; }
        *c = k % 4;
        return true;
    }
    if (k / 4 != (page & 1)) return false;
    *r = KBD_NOTE_ROWS - 1 - vr;
    *c = k % 4;
    return true;
}
int  hwv2PageOf(int vr, int vc) {
    if (layout == HWV2_LAYOUT_NOTES) return 0;
    if (layout == HWV2_LAYOUT_FOLD) return vr >= 2 ? ((page & 2) | (vr == 2 ? 1 : 0)) : ((page & 1) | (vr == 1 ? 2 : 0));
    return (KBD_COLS - 1 - vc) / 4;
}
int  hwv2Layout() { return layout; }
void hwv2SetLayout(int lay) {
    if (lay == layout) return;
    layout = lay;
    page = 0;                                   // a new layout starts on its first page (FOLD: the steps)
}

// The function row F1..F4 = the first board's B1..B4 (the owner, 2026-11-29: "ce que tu appelles F1-4 se comporte comme B1-4"; no pages,
// no octave keys: the 16 keys are enough). PLAY is B1 too (play / pause, held: the menu); B1..B3 are quick accesses (main.cpp's
// hwv2QuickTick(), taken with hwv2QuickTake()).
void hwv2InFn(int f, bool down) {
    if (f < 0 || f > 3) return;
    fnHeld[f] = down;
    hwv2SetKey(KBD_MENU_ROW, kButtonCol[f], down);
}

void hwv2InScannerBit(int bit, bool down) {
    if (bit == HWV2_BIT_ENC_A || bit == HWV2_BIT_ENC_B) { encPush[bit - HWV2_BIT_ENC_A] = down; return; }
    if (bit < 0 || bit >= 20) return;
    if (bit / 4 == 4) hwv2InFn(bit % 4, down);
    else hwv2InPad(bit / 4, bit % 4, down);
}

void hwv2InButton(int b, bool down) {
    if (b < 0 || b > 3) return;
    btnHeld[b] = down;
    if (b == 0) return;   // PLAY: the automation's record button (main.cpp's src/auto_rec.inc, 2026-12-03); play is F1
    else if (down) quickPressed.fetch_or(1 << (b - 1));         // B1..B3: the mode's buttons (main.cpp's hwv2QuickTick())
}
void hwv2InEncDetents(int e, int n) { if ((e == 0 || e == 1) && n) { encDetents[e].fetch_add(n); encTotal[e] += n; } }
void hwv2InEncPush(int e, bool down) { if (e == 0 || e == 1) encPush[e] = down; }
static volatile bool knobTest[HWV2_KNOBS];   // the USB test bridge holds this pot (hwv2TestKnob()): the scan's readings ignored
void hwv2InKnob(int k, float pos) { if (k >= 0 && k < HWV2_KNOBS && !knobTest[k]) knobPos[k] = pos < 0 ? 0 : pos > 1 ? 1 : pos; }
void hwv2TestKnob(int k, float pos) {   // (src/hw_test.cpp's "knob"; pos < 0: given back to the pot)
    if (k < 0 || k >= HWV2_KNOBS) return;
    if (pos < 0.0f) { knobTest[k] = false; return; }
    knobTest[k] = true; knobPos[k] = pos > 1 ? 1 : pos;
}
void hwv2InJoy(int x, int y) { joyRaw[0] = x; joyRaw[1] = y; }
void hwv2InJoyPush(bool down) { joyPush = down; }
void hwv2InBattery(uint16_t raw, uint16_t mv) { battRaw = raw; battMv = mv; }

void hwv2InReleaseAll() {
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) hwv2InPad(r, c, false);
    for (int f = 0; f < 4; f++) hwv2InFn(f, false);
    for (int b = 0; b < 4; b++) hwv2InButton(b, false);
    encPush[0] = encPush[1] = false;
}

// ---- keyboard.h (the queue's consumer side) ----
bool getNextKeyEvent(uint8_t& row, uint8_t& col, bool& pressed) {
    if (qHead == qTail) return false;
    row = queue[qTail].row; col = queue[qTail].col; pressed = queue[qTail].pressed;
    qTail = (uint8_t)((qTail + 1) % KEY_QUEUE_SIZE);
    return true;
}
void setNoteKeyCallback(NoteKeyCallback cb) { noteCb = cb; }

// ---- board_hwv2.h ----
int   hwv2Page() { return page; }
void  hwv2SetPage(int p) { page = p & 3; }
bool  hwv2FnHeld(int f) { return f >= 0 && f < 4 && fnHeld[f]; }
bool  hwv2ButtonHeld(int b) { return b >= 0 && b < 4 && btnHeld[b]; }
int   hwv2QuickTake() { return quickPressed.exchange(0); }
bool  hwv2EncPushHeld(int e) { return (e == 0 || e == 1) && encPush[e]; }
bool  hwv2JoyPushHeld() { return joyPush; }
int   hwv2EncTotal(int e) { return e == 0 || e == 1 ? encTotal[e] : 0; }
bool  hwv2PadHeld(int r, int c) { return r >= 0 && r < 4 && c >= 0 && c < 4 && padDown[r][c]; }
float hwv2KnobPos(int k) { return k >= 0 && k < HWV2_KNOBS ? knobPos[k] : 0.0f; }
int   hwv2EncTake(int e) { return e == 0 || e == 1 ? encDetents[e].exchange(0) : 0; }
#ifdef SIMULATOR
extern bool g_simJoySW;                         // the simulator's joystick (the window's, the runner's "click")
extern float g_simJoyX, g_simJoyY;
bool  hwv2ClickHeld() { return joyPush || encPush[1] || g_simJoySW; }   // (encoder A's push: the menu, main.cpp)
uint16_t hwv2MuxRaw(int) { return 0; }
// As the board's scan gives it once inverted (rev A's axes read reversed): the first board's simulated ADC (hal/Arduino.h's analogRead).
int   hwv2JoyRaw(int axis) {
    const float v = axis ? -g_simJoyY : g_simJoyX;
    return (int)((v * 0.5f + 0.5f) * 4095.0f);
}
#else
bool  hwv2ClickHeld() { return joyPush || encPush[1]; }
int   hwv2JoyRaw(int axis) { return joyRaw[axis ? 1 : 0]; }
#endif
uint16_t hwv2BattRaw() { return battRaw; }
uint16_t hwv2BattMv() { return battMv; }
#endif
