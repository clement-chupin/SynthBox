# src/modes/photo.inc

src/modes/photo.inc, lines 45-350, 31 functions.

> MEDIA's photos on HWV2's colour screen (2026-12-17, the owner: "je veux que le mode MEDIA permette de lire les .png / .jpg de la carte sd"). Until now a .png / .jpg became a 1-bit 128 x 128 .bvid (the first board's OLED, still so on HWV1). Here the picture is decoded in colour straight from the card (include/jpegdec.h's imgFitDecode(): JPEGDEC / a streaming PNG decoder, never the whole file in memory; the simulator: stb_image), fit into the 128 x 160 (aspect kept, black around) as RGB565 (40 KB of PSRAM, taken at the first photo and kept: the display task may still be sending it) and shown under the drawing (include/grv_color.h's photo layer). encoder B turned   the folder's next / previous picture        the click             back to the list encoder A turned   the zoom, x1 .. x16 (2026-12-17, the owner: "je veux pouvoir zoomer et faire tourner la photo") the joystick       moves in ...

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (14), [include/grv_color.h](./include_grv_color_h.md) (11), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (5), [include/img_fit.h](./include_img_fit_h.md) (5), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (5), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (3), [src/smp_import.cpp](./src_smp_import_cpp.md) (3), [simulator/hal/freertos/task.h](./simulator_hal_freertos_task_h.md) (2)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (32), [src/hw_test.cpp](./src_hw_test_cpp.md) (28), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (8), [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (8), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/main.cpp § DISPLAY TASK](./src_main_cpp_DISPLAY_TASK.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 45 | `phShowing()` |  |  |
| 47 | `phRead(void* ctx, uint8_t* buf, size_t n)` |  |  |
| 52 | `phSeek(void* ctx, size_t pos)` |  |  |
| 54 | `phAsk()` |  | millis |
| 59 | `phOpen(const String& path)` | MEDIA's click on a .png / .jpg (the path built from the list's cursor) | phAsk |
| 60 | `phClose()` |  | colPhotoShow, free |
| 68 | `phStep(int dir)` | the folder's next picture (dir +1 / -1), wrapping; | buildSdFilePath, isImgFile, phOpen |
| 80 | `phIndex(int* count)` | its place among the folder's pictures (1-based) | isImgFile |
| 88 | `phRun()` | the job: s_phJobPath decoded into s_phTmp (the task's, or phTick()'s on the simulator) | millis |
| 111 | `phTaskFn(void*)` |  | phRun, ulTaskNotifyTake |
| 122 | `phPreview(const ImgView& v)` | s_phBuf redrawn for view v from what it shows (s_phShownView): each screen pixel's point of the picture, looked up where the shown view put it (nearest; | imgViewCrop, smpBigAlloc |
| 163 | `phViewChanged()` | the view changed: shown at once (coarse), decoded again | millis, phAsk, phPreview |
| 166 | `phJoy()` | the joystick moves a zoomed picture: full deflection, the view's width a second, the way it points on the screen | imgViewClamp, imgViewCrop, millis, phAsk, phPreview |
| 192 | `phTick()` |  | free, millis, phJoy, phRun, phStep, smpBigAlloc, xTaskNotifyGive |
| 228 | `phExit(uint8_t)` |  | phClose |
| 231 | `phEnc(int ea, int eb)` | encoder B: the next / previous picture; | imgViewClamp, millis, phStep, phViewChanged |
| 248 | `phModeBtn(int i, char* lbl, size_t n, bool act)` |  | millis, phViewChanged |
| 258 | `phZoomTag(int y)` | the zoom and the turn, a second after a change (a tag in the bottom right corner, its text's baseline at y) | colRect, millis |
| 267 | `phDraw()` | true: the screen is the picture's (MEDIA's own drawing skipped) | colPhotoShow, colRect, phIndex, phZoomTag |
| 313 | `simtPhoto(int k)` | the runner's photo* metrics | phIndex |
| 336 | `simtMediaDir(const char* path)` |  | phClose, sdListDir |
| 339 | `phShowing()` |  |  |
| 340 | `phOpen(const String&)` |  |  |
| 341 | `phClose()` |  |  |
| 342 | `phEnc(int, int)` |  |  |
| 343 | `phModeBtn(int, char*, size_t, bool)` |  |  |
| 344 | `phDraw()` |  |  |
| 345 | `phTick()` |  |  |
| 346 | `phExit(uint8_t)` |  |  |
| 347 | `simtPhoto(int)` |  |  |
| 348 | `simtMediaDir(const char* path)` |  | sdListDir |
