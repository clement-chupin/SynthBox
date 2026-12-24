// HWV2 (the friend's GRV-mini) under GrvEP: the keyboard.h API (src/keyboard.cpp's, for the TCA8418 of the first board) and the board's
// other inputs, phase 1 of structure/HWV2_PLAN.md (include/board_hwv2.h says what stands in for what).
//
// One scan task on core 0 (priority 8, as keyboard.cpp's): every 5 ms the key scanner on I2C (a CH32V006 at 0x42: the 20 keys, the two
// encoders and their pushes, an 8-byte frame with a check byte), every 10 ms the analog mux (the 8 pots, the joystick, PLAY / B1-B3, the
// joystick's push), every 100 ms the power switch + battery (channel 7). The reading of the scanner, the mux and the I2C bus recovery are
// ported from the friend's framework/boards/hwv2/input_esp32.cpp (2026-11-23). What they map to (the page, the virtual 5 x 8 grid, the
// encoders' detents) is src/hwv2/hwv2_map.cpp's, shared with the simulator: this file only reads the hardware and feeds it (hwv2In*()).
#if defined(ESP_PLATFORM) && !defined(SIMULATOR) && defined(GRVEP_HWV2)
#include <Arduino.h>
#include <Wire.h>
#include "HWConfig.h"
#include "keyboard.h"
#include "board_hwv2.h"

namespace {
// ---- the scanner's frame (hwv2_layout.h in the friend's repo) ----
constexpr int kFrame = 8;
constexpr int kInputs = 22;                     // 20 keys (bit row * 4 + col; rows 0..3 = the 4 x 4 from the top, row 4 = the function row), 2 pushes
constexpr int kCountsPerDetent = 4;
constexpr int kLost = 20;                       // failed reads in a row before the scanner counts as gone (100 ms)
constexpr int kKeyPeriodMs = 5, kAnalogEvery = 2, kSensorEvery = 20;

// ---- the mux's channels (by U2's pins) ----
enum : uint8_t { MX_R1 = 0, MX_PLAY = 1, MX_B1 = 2, MX_B2 = 3, MX_B3 = 4, MX_JOY_SW = 5, MX_JOY_X = 6, MX_PWR = 7, MX_R2 = 8, MX_VOLUME = 9,
                 MX_K4 = 10, MX_K3 = 11, MX_K2 = 12, MX_K1 = 13, MX_R3 = 14, MX_JOY_Y = 15 };
const uint8_t kKnobChannel[HWV2_KNOBS] = {MX_VOLUME, MX_K1, MX_K2, MX_K3, MX_K4, MX_R1, MX_R2, MX_R3};
#ifndef HWV2_KNOBS_REVERSED
#define HWV2_KNOBS_REVERSED 1                   // rev A's pots read reversed (the wiper is high at the knob's low end); rev B swaps the pins: 0
#endif
#ifndef HWV2_JOY_INVERT_X
#define HWV2_JOY_INVERT_X 1                     // both axes read reversed on rev A
#endif
#ifndef HWV2_JOY_INVERT_Y
#define HWV2_JOY_INVERT_Y 1
#endif
constexpr int kKnobMargin = 40;                 // raw counts left at each end of the travel

// The 4 buttons on the mux (what they stand in for: hwv2_map.cpp's kButtonCol).
struct Button { uint8_t channel; const char* name; bool down; uint8_t stable; bool seenUp; };
Button buttons[4] = {                           // hwv2InButton()'s order
    {MX_PLAY, "PLAY", false, 0, false},          // = B1: play, held = the menu
    {MX_B1,   "B1",   false, 0, false},          // = B2
    {MX_B2,   "B2",   false, 0, false},          // = B3: FX
    {MX_B3,   "B3",   false, 0, false},          // = B4
};

// ---- the scanner ----
bool scannerSeen = false, scannerWarned = false;
int scannerFailures = 0;
uint32_t scannerInputs = 0;
uint8_t scannerCounts[2];
int encCounts[2];
volatile uint32_t pollCount = 0, maxInterval = 0, lastPollMs = 0;

bool scannerRead(uint8_t* f) {
    if (Wire.requestFrom((uint8_t)HW_SCANNER_ADDR, (size_t)kFrame) != kFrame) return false;
    uint8_t check = 0xA5;
    for (int i = 0; i < kFrame; i++) { f[i] = (uint8_t)Wire.read(); check ^= f[i]; }
    return check == 0;
}

void scanScanner() {
    uint8_t f[kFrame];
    if (!scannerRead(f)) {
        if (scannerFailures < kLost && ++scannerFailures == kLost && (scannerSeen || !scannerWarned)) {
            scannerWarned = true;
            Serial.printf("[KBD] the key scanner does not answer at 0x%02X\n", HW_SCANNER_ADDR);
            for (int b = 0; b < kInputs; b++) if (scannerInputs >> b & 1) hwv2InScannerBit(b, false);   // held keys let go: no note rings on
            scannerInputs = 0;
            scannerSeen = false;
        }
        return;
    }
    scannerFailures = 0;
    const uint32_t in = f[0] | (uint32_t)f[1] << 8 | (uint32_t)f[2] << 16;
    if (!scannerSeen) {                         // the first frame: what is held now made no press, the counts start anywhere
        scannerSeen = true;
        scannerInputs = in;
        scannerCounts[0] = f[3]; scannerCounts[1] = f[4];
        Serial.println("[KBD] key scanner found");
    }
    for (int b = 0; b < kInputs; b++) if ((in ^ scannerInputs) >> b & 1) hwv2InScannerBit(b, in >> b & 1);
    scannerInputs = in;
    for (int e = 0; e < 2; e++) {
        encCounts[e] += (int8_t)(f[3 + e] - scannerCounts[e]);
        scannerCounts[e] = f[3 + e];
        const int steps = encCounts[e] / kCountsPerDetent;
        if (steps) { encCounts[e] -= steps * kCountsPerDetent; hwv2InEncDetents(e, steps); }
    }
}

// ---- the mux ----
const uint8_t kSelect[4] = {MUX_S0, MUX_S1, MUX_S2, MUX_S3};
volatile uint16_t muxLast[16];                  // each channel as last read (the INPUT mode, hwv2MuxRaw())
uint16_t muxRead(uint8_t ch, int reads) {
    for (int i = 0; i < 4; i++) digitalWrite(kSelect[i], (ch >> i) & 1);
    delayMicroseconds(15);
    analogRead(MUX_COM);                        // the ADC's sample capacitor still holds the channel before: thrown away
    int sum = 0;
    for (int i = 0; i < reads; i++) sum += analogRead(MUX_COM);
    muxLast[ch & 15] = (uint16_t)(sum / reads);
    return (uint16_t)(sum / reads);
}

float knobSmooth[HWV2_KNOBS];
bool joyRestHigh = false;                       // the joystick push reads high at rest (measured at boot)

float knobNorm(float raw) {
    if (HWV2_KNOBS_REVERSED) raw = 4095.0f - raw;
    const float v = (raw - kKnobMargin) / (4095.0f - 2 * kKnobMargin);
    return v < 0 ? 0 : v > 1 ? 1 : v;
}

// A read of the ADC costs ~50 us (adc_oneshot_read() waits for it): this scan made 60 every 10 ms, a third of core 0 (measured
// 2026-12-07 with the bridge's "cpu", the scan task "kbd" at 31-38 %, 3.3 ms a pass). Now the knobs in turns, half of them a pass (each
// every 20 ms: 50 Hz, the smoothing a little stronger: ~1.3x the noise, 56 ms), 3 reads each, the joystick 2: 32 reads a pass.
void scanAnalog() {
    static uint8_t half = 0;
    for (int k = half; k < HWV2_KNOBS; k += 2) {
        knobSmooth[k] += ((float)muxRead(kKnobChannel[k], 3) - knobSmooth[k]) * 0.3f;
        hwv2InKnob(k, knobNorm(knobSmooth[k]));
    }
    half ^= 1;
    const int x = muxRead(MX_JOY_X, 2), y = muxRead(MX_JOY_Y, 2);
    hwv2InJoy(HWV2_JOY_INVERT_X ? 4095 - x : x, HWV2_JOY_INVERT_Y ? 4095 - y : y);
    {   // the joystick's push, as a button: counted once seen up (the friend's input_esp32.cpp: a line stuck high must not hold the click),
        // two scans of a new level
        static bool down = false; static uint8_t stable = 0;
        // its level at rest is measured at boot (joyRestHigh): this board's push reads high at rest and low pushed (2026-11-30: taken
        // for "pushed" for ever, the click never had an edge)
        const bool now = (muxRead(MX_JOY_SW, 1) > 2048) != joyRestHigh;
        if (now == down) stable = 0;
        else if (++stable >= 2) { down = now; stable = 0; hwv2InJoyPush(now); }
    }
    for (int i = 0; i < 4; i++) {
        Button& b = buttons[i];
        const bool now = muxRead(b.channel, 1) > 2048;
        if (!b.seenUp) {                        // rev A, bodge 1: a button that reads pushed at the start counts once it was seen up
            if (now) continue;
            b.seenUp = true;
            Serial.printf("[INPUT] %s is up: it counts from now on\n", b.name);
        }
        if (now == b.down) { b.stable = 0; continue; }
        if (++b.stable >= 2) { b.down = now; b.stable = 0; hwv2InButton(i, now); }
    }
}

void scanSensors() {
    const uint16_t raw = muxRead(MX_PWR, 4);
    for (int i = 0; i < 4; i++) digitalWrite(kSelect[i], (MX_PWR >> i) & 1);
    delayMicroseconds(15);
    analogReadMilliVolts(MUX_COM);
    uint32_t mv = 0;
    for (int i = 0; i < 4; i++) mv += analogReadMilliVolts(MUX_COM);
    hwv2InBattery(raw, (uint16_t)(mv / 4));
}

// ---- injected keys (the USB test bridge, src/hw_test.cpp): applied on this task, as real ones ----
struct Inj { uint8_t r, c; bool down; };
Inj inj[16];
volatile uint8_t injHead = 0, injTail = 0;
void applyInjected() {
    while (injTail != injHead) {
        const Inj i = inj[injTail];
        injTail = (uint8_t)((injTail + 1) % 16);
        hwv2SetKey(i.r, i.c, i.down);
    }
}

volatile uint32_t s_usKeys = 0, s_usAnalog = 0, s_usSens = 0, s_scanN = 0;   // the scan's cost (hwv2ScanCost(), the bridge's "cpu")
void scanTask(void*) {
    TickType_t wake = xTaskGetTickCount();
    uint32_t tick = 0;
    for (;;) {
        uint32_t t0 = micros();
        pollKeyboard();
        uint32_t t1 = micros(); s_usKeys += t1 - t0;
        if (tick % kSensorEvery == 0) { scanSensors(); const uint32_t t2 = micros(); s_usSens += t2 - t1; t1 = t2; }
        if (tick++ % kAnalogEvery == 0) { scanAnalog(); s_usAnalog += micros() - t1; }
        s_scanN++;
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(kKeyPeriodMs));
    }
}

// A reset restarts the ESP32 alone: the scanner and the codec stay powered, and one caught in the middle of a byte holds SDA low. Up to
// nine clocks finish its byte, a STOP frees the bus (the friend's i2c_bus_recover()).
void i2cRecover() {
    pinMode(HW_I2C_SDA, INPUT_PULLUP);
    pinMode(HW_I2C_SCL, INPUT_PULLUP);
    delayMicroseconds(10);
    if (digitalRead(HW_I2C_SCL) == LOW) { Serial.printf("[I2C] SCL (GPIO %d) is held low: the bus cannot work\n", HW_I2C_SCL); return; }
    if (digitalRead(HW_I2C_SDA) == HIGH) return;
    digitalWrite(HW_I2C_SCL, HIGH);
    pinMode(HW_I2C_SCL, OUTPUT_OPEN_DRAIN);
    int clocks = 0;
    while (clocks < 9 && digitalRead(HW_I2C_SDA) == LOW) {
        digitalWrite(HW_I2C_SCL, LOW); delayMicroseconds(5);
        digitalWrite(HW_I2C_SCL, HIGH); delayMicroseconds(5);
        clocks++;
    }
    digitalWrite(HW_I2C_SDA, HIGH);
    pinMode(HW_I2C_SDA, OUTPUT_OPEN_DRAIN);
    digitalWrite(HW_I2C_SCL, LOW); delayMicroseconds(5);
    digitalWrite(HW_I2C_SDA, LOW); delayMicroseconds(5);
    digitalWrite(HW_I2C_SCL, HIGH); delayMicroseconds(5);
    digitalWrite(HW_I2C_SDA, HIGH); delayMicroseconds(5);
    pinMode(HW_I2C_SDA, INPUT_PULLUP);
    pinMode(HW_I2C_SCL, INPUT_PULLUP);
    Serial.printf("[I2C] SDA was held low at the start: %s after %d clocks\n", digitalRead(HW_I2C_SDA) == HIGH ? "freed" : "STILL LOW", clocks);
}
}  // namespace

// ---- keyboard.h ----
void setupKeyboard() {
    i2cRecover();
    Wire.begin(HW_I2C_SDA, HW_I2C_SCL, 400000);
    Wire.setTimeOut(10);                        // a bus that hangs must not hold up the pots
    for (int i = 0; i < 4; i++) pinMode(kSelect[i], OUTPUT);
    pinMode(MUX_COM, INPUT);
    analogReadResolution(12);
    for (int k = 0; k < HWV2_KNOBS; k++) { knobSmooth[k] = (float)muxRead(kKnobChannel[k], 4); hwv2InKnob(k, knobNorm(knobSmooth[k])); }
    for (Button& b : buttons) {
        b.seenUp = muxRead(b.channel, 1) <= 2048;
        if (!b.seenUp) Serial.printf("[INPUT] %s reads pushed at the start: ignored until it is seen up\n", b.name);
    }
    {   // the push's level at rest: 8 readings (a push held at boot would invert it: unlikely, and the next boot puts it right)
        int high = 0;
        for (int i = 0; i < 8; i++) { high += muxRead(MX_JOY_SW, 1) > 2048; delayMicroseconds(200); }
        joyRestHigh = high >= 4;
        Serial.printf("[INPUT] JOY PUSH rests %s (pushed = %s)\n", joyRestHigh ? "HIGH" : "LOW", joyRestHigh ? "LOW" : "HIGH");
    }
    Serial.printf("[INPUT] raw at boot: PLAY %u B1 %u B2 %u B3 %u JOY PUSH %u (pushed > 2048)\n", (unsigned)muxRead(MX_PLAY, 1),
                  (unsigned)muxRead(MX_B1, 1), (unsigned)muxRead(MX_B2, 1), (unsigned)muxRead(MX_B3, 1), (unsigned)muxRead(MX_JOY_SW, 1));
    scanAnalog();
    // its stack in PSRAM (2026-12-18: the internal heap was ~11 KB after boot): it never writes the flash, Wire and the ADC copy into
    // their own buffers; internal RAM if the PSRAM has no room
    if (xTaskCreatePinnedToCoreWithCaps(scanTask, "kbd", 4096, nullptr, 8, nullptr, 0, MALLOC_CAP_SPIRAM) != pdPASS)
        xTaskCreatePinnedToCore(scanTask, "kbd", 4096, nullptr, 8, nullptr, 0);
}

void pollKeyboard() {
    const uint32_t now = millis();
    if (lastPollMs && now - lastPollMs > maxInterval) maxInterval = now - lastPollMs;
    lastPollMs = now;
    pollCount = pollCount + 1;
    applyInjected();
    scanScanner();
}

void recoverKeyboard() {}
uint8_t readTcaGpios() { return 0; }

void kbdGetStats(uint32_t& n, uint32_t& maxMs) { n = pollCount; maxMs = maxInterval; pollCount = 0; maxInterval = 0; }

bool kbdInject(uint8_t row, uint8_t col, bool down) {
    const uint8_t next = (uint8_t)((injHead + 1) % 16);
    if (next == injTail || row >= KBD_ROWS || col >= KBD_COLS) return false;
    inj[injHead] = {row, col, down};
    injHead = next;
    return true;
}

// The scan task's cost since the last call: us a pass of 5 ms for the scanner, the mux, the sensors
void hwv2ScanCost(uint32_t* keys, uint32_t* analog, uint32_t* sens) {
    const uint32_t n = s_scanN ? s_scanN : 1;
    *keys = s_usKeys / n; *analog = s_usAnalog / n; *sens = s_usSens / n;
    s_usKeys = s_usAnalog = s_usSens = s_scanN = 0;
}
uint16_t hwv2MuxRaw(int ch) { return muxLast[ch & 15]; }
uint32_t hwv2ScannerRaw() { return scannerInputs; }   // the scanner's inputs as last read (bit row * 4 + col, 20 / 21 the encoders' pushes)
#endif
