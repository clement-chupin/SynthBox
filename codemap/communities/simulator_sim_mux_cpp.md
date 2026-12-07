# simulator/sim_mux.cpp

simulator/sim_mux.cpp, lines 32-74, 3 functions.

> sim_mux.cpp — replaces mux.cpp in simulator build readPots() in main.cpp: x = muxCache[2+i*2]-2048, y = muxCache[3+i*2]-2048 angle = atan2(y,x); delta = angle - prevAngle  (with wrap fix) accum += sign * delta * 50/PI;  sign=(i<=1)?+1:-1 value += accum * 0.01            pMax=(i==0)?2:1

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 32 | `Multiplexer::Multiplexer(uint8_t s0, uint8_t s1, uint8_t s2, uint8_t s3, uint8_t com)` |  |  |
| 36 | `Multiplexer::getValue(uint8_t addr)` |  |  |
| 71 | `Multiplexer::dRead(uint8_t addr)` |  | getValue |
