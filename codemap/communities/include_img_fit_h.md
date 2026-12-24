# include/img_fit.h

include/img_fit.h, lines 13-266, 6 functions.

> A picture fit into a box (2026-12-17, MEDIA's photos on HWV2's colour screen): the decoders hand their pixels over in raster order (PNG a row at a time, JPEG an MCU row at a time, rows never going back), each source pixel is added to the box pixel it falls in (a box filter: every source pixel counts), and a box row is written out once no later source row can reach it. Only a few box rows are held at once (kRows), so the memory does not grow with the picture (a 4000 x 3000 photo needs nothing more than a 64 x 48 one). A source smaller than the box is enlarged by the caller instead (ImgFit needs at least one source pixel a box pixel). Portable: the board (include/jpegdec.h) and the simulator (simulator/hal/jpegdec.h) share it.

Calls into: [src/smp_import.cpp](./src_smp_import_cpp.md) (7), [engine/core/heap.cpp](./engine_core_heap_cpp.md) (5), [src/hw_test.cpp](./src_hw_test_cpp.md) (3), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (3), [src/hwv2/wifi_xfer.cpp](./src_hwv2_wifi_xfer_cpp.md) (3), [simulator/sim_window_hwv2.cpp](./simulator_sim_window_hwv2_cpp.md) (3), [engine/offline/process.cpp](./engine_offline_process_cpp.md) (2)

Called from: [src/modes/photo.inc](./src_modes_photo_inc.md) (5)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 13 | `imgCalloc(size_t n, size_t sz)` | (PSRAM: the internal RAM is the card's DMA's) |  |
| 18 | `imgCalloc(size_t n, size_t sz)` |  | begin, free, put, split |
| 98 | `imgFitSize(int w, int h, int boxW, int boxH, int* fw, int* fh)` | The box size a w x h picture takes in a boxW x boxH box, its aspect kept. |  |
| 116 | `imgViewCrop(int w, int h, const ImgView& v)` | What a view of a w x h picture shows: the source rectangle (x0, y0, cw, ch) drawn as fw x fh, centred in the box (boxW x boxH, the screen in the picture's ow... |  |
| 136 | `imgViewClamp(int w, int h, ImgView* v)` | the view's centre kept where imgViewCrop() puts it (a pan stops at the picture's edge) | imgViewCrop, put |
| 176 | `imgFitEnlarge(const uint8_t* rgb, int w, int h, int dw, int dh, ImgPlac...)` | A small picture held whole (RGB888 w x h) enlarged into the box, bilinear (2026-12-18: nearest pixel looked blocky on a zoom). | begin, finish, flush, free, imgCalloc, imgViewCrop, put |
