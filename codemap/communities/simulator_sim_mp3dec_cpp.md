# simulator/sim_mp3dec.cpp

simulator/sim_mp3dec.cpp, lines 41-243, 11 functions.

> sim_mp3dec.cpp — Helix MP3 API implementation (libmpg123 via dlopen on Linux/ Android, bundled minimp3 on Windows — see the per-platform comments below). audio_engine.cpp uses the Helix streaming API (MP3InitDecoder / MP3Decode / etc.). On the real device this comes from chmorgan/esp-libhelix-mp3. API contract with audio_engine.cpp: MP3Decode(dec, &ptr, &bytesLeft, frameBuf, 0):

Called from: [src/smp_import.cpp](./src_smp_import_cpp.md) (12)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 41 | `MP3InitDecoder(void)` |  |  |
| 46 | `MP3FreeDecoder(HMP3Decoder hDec)` |  |  |
| 48 | `MP3FindSyncWord(unsigned char* buf, int nBytes)` |  |  |
| 81 | `MP3GetLastFrameInfo(HMP3Decoder hDec, MP3FrameInfo* info)` |  |  |
| 93 | `MP3GetNextFrameInfo(HMP3Decoder /*hDec*/, MP3FrameInfo* info, unsigned char* ...)` |  |  |
| 133 | `ensureMpg123()` |  |  |
| 162 | `MP3InitDecoder(void)` |  | ensureMpg123 |
| 171 | `MP3FreeDecoder(HMP3Decoder hDec)` |  |  |
| 179 | `MP3FindSyncWord(unsigned char* buf, int nBytes)` | Scan for MP3 sync word (0xFF followed by 0xE0..0xFF) |  |
| 226 | `MP3GetLastFrameInfo(HMP3Decoder hDec, MP3FrameInfo* info)` |  |  |
| 238 | `MP3GetNextFrameInfo(HMP3Decoder /*hDec*/, MP3FrameInfo* info, unsigned char* ...)` |  |  |
