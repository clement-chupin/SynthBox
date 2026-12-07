#pragma once
// The second prototype (HWV2, the friend's GRV-mini) under GrvEP's code: what src/hwv2/board_hwv2.cpp gives main.cpp besides the
// keyboard.h API it implements. Phase 1 of structure/HWV2_PLAN.md: every mode keeps its own 4 x 8 key grid, 4 buttons and 7 pots;
// this board shows that grid through its 4 x 4 keys, half a grid at a time (the "page"), and its parts stand in for the old ones:
//
//   old board                      HWV2
//   B1 B2 B3 B4 (row 4, cols 7..4) PLAY B1 B2 B3 (the 4 buttons on the mux)
//   4 x 8 note keys                the 4 x 4 shows half of the grid, F1 = page A, F2 = page B (the layout per mode: COLS, FOLD below)
//   P1 (volume)                    VOLUME
//   P2, P3 (menu, mode values)     encoders A, B (one detent = one menu item = 0.08 of a value)
//   P4..P7                         K1..K4 (pots with end stops: their moves are sent as an endless pot's turns, no value jumps)
//   joystick + click               the joystick; its push or either encoder's push = the click
//   (none)                         R1..R3, F3, F4: free in phase 1 (structure/HWV2_PLAN.md)
#ifdef GRVEP_HWV2
#include <stdint.h>

#define HWV2_KNOBS 8        // 0 VOLUME, 1..4 K1..K4, 5..7 R1..R3
#define HWV2_ENC_DETENT_VALUE 0.08f
// How the 4 x 4 shows the virtual 4 x 8 grid (src/hwv2/hwv2_map.cpp's hwv2PadToGrid()): COLS = half of the columns a page (page A the
// first board's left half, page bit 1 its right half: B1 in main.cpp); FOLD (2026-11-30) = the top two rows 8 steps (grid row 3, steps
// 1-8; page bit 1: row 2, 9-16: B1), the bottom two a grid row of 8 (row 0: the pads / parts; page bit 2: row 1, their 2nd function: B2).
// main.cpp picks one per mode (hwv2LayoutFor()).
#define HWV2_LAYOUT_COLS 0
#define HWV2_LAYOUT_FOLD 1
#define HWV2_LAYOUT_NOTES 2              // the melodic modes: rows a fourth apart (the owner, 2026-11-29), F3 / F4 the octave
#define HWV2_BIT_ENC_A 20   // the scanner's bits: row * 4 + col (rows 0..3 the 4 x 4 from the top, row 4 the function row), then the pushes
#define HWV2_BIT_ENC_B 21

// ---- inputs (src/hwv2/hwv2_map.cpp): the board's scan task and the simulator feed the mapping through these ----
void  hwv2InScannerBit(int bit, bool down);  // a scanner bit changed (a 4 x 4 key, a function key, an encoder's push)
void  hwv2InPad(int row, int col, bool down);
void  hwv2TestKnob(int k, float pos);         // the USB test bridge holds pot k at pos (< 0: released)   // a 4 x 4 key, row 0 = the top
void  hwv2InFn(int f, bool down);            // a function-row key, 0..3 = F1..F4
void  hwv2InButton(int b, bool down);        // 0..3 = PLAY, B1, B2, B3, debounced
void  hwv2InEncDetents(int e, int n);        // encoder e (0 = A, 1 = B) turned n detents (+ = clockwise)
void  hwv2InEncPush(int e, bool down);
void  hwv2InKnob(int k, float pos);          // knob k (VOLUME, K1..K4, R1..R3) sits at pos, 0..1
void  hwv2InJoy(int x, int y);               // 0..4095 each, already inverted as rev A needs
void  hwv2InJoyPush(bool down);
void  hwv2InBattery(uint16_t raw, uint16_t mv);
void  hwv2InReleaseAll();                    // every key and button let go (the scanner lost)
void  hwv2SetKey(uint8_t row, uint8_t col, bool down);   // a key of the virtual grid, as keyboard.cpp's scan gives it
bool  hwv2PadHeld(int row, int col);
int   hwv2Layout();
void  hwv2SetLayout(int layout);             // a change goes back to page A
void  hwv2PadToGrid(int page, int layout, int row, int col, int* gridRow, int* gridCol);
int   hwv2PageOf(int gridRow, int gridCol);   // the page that shows that grid key (the current layout)
bool  hwv2GridToPad(int gridRow, int gridCol, int* row, int* col);   // where the current page shows that grid key (false: not shown)

int   hwv2Page();                        // bits: 1 = the other half (COLS) / steps 9-16 (FOLD), 2 = FOLD's top rows on grid row 1
void  hwv2SetPage(int page);
bool  hwv2FnHeld(int f);                 // a key of the function row (0..3) is held
bool  hwv2ButtonHeld(int b);             // PLAY, B1, B2, B3 (0..3) held
int   hwv2QuickTake();                   // B1..B3 pressed since the last call (bit 0..2): the quick accesses
bool  hwv2EncPushHeld(int e);
bool  hwv2JoyPushHeld();
int   hwv2EncTotal(int e);               // encoder e's detents since boot
uint16_t hwv2MuxRaw(int ch);
uint32_t hwv2ScannerRaw();               // the scanner's input bits as last read (the board; hw_test's rawall)             // the mux's channel ch as last read (0..4095; the INPUT mode; 0 in the simulator)
float hwv2KnobPos(int k);                // where knob k sits, 0..1 (0 until the scan task has read it)
int   hwv2EncTake(int e);                // encoder e's detents since the last call (+ = clockwise)
bool  hwv2ClickHeld();                   // the joystick's push or an encoder's push
int   hwv2JoyRaw(int axis);              // 0..4095, the joystick's axis (0 = X, 1 = Y), inverted as rev A needs
uint16_t hwv2BattRaw();                  // mux channel 7: the battery while switched on, 0 V switched off (or no battery)
uint16_t hwv2BattMv();
// The LEDs this board has besides the keys': the function row (the page), the pots (their values: pass the 8 values 0..1, < 0 = off)
// and the VU meter (the output's peak). Called by main.cpp after the mode's own LED code, before FastLED.show().
void  hwv2LedsBoard(const float* knobValues, uint8_t caughtMask);   // bit k: knob k has caught its value (bright), else dim
#endif
