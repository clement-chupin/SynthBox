# src/modes/mode_table.inc

src/modes/mode_table.inc, lines 254-261, 1 functions.

> The modes' table (proposition 05: main.cpp cut into modes, one step at a time). One entry per AppMode, IN AppMode'S ORDER, each carrying its own id: kModesInOrder() checks it at compile time, so a missing or misplaced entry no longer compiles (the positional kVizMode[] / kIsSeq[] it replaces could silently shift: CLAUDE.md's "two positional arrays indexed by AppMode"). Every mode has its name and flags here; a mode moved into its own file under src/modes/ also has its hooks, and main.cpp's central switches call them before their own cases: enter / exit    switchMode(), where the mode's own if-blocks used to be (exit: before currentMode changes) play            B1's short press (handleButtonLogical()'s B1 switch)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 254 | `kModesInOrder()` |  |  |
