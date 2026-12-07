#pragma once
// The SD card as GrvEP's code names it: `SD`. The first board reads it over SPI (Arduino's SD); HWV2 has a 4-bit SDMMC slot (Arduino's
// SD_MMC: the same fs::FS API, readRAW / writeRAW included, DMA transfers instead of polled SPI). Its start: grvSdBegin() (main.cpp).
#include <SD.h>
#if defined(GRVEP_HWV2) && !defined(SIMULATOR)
#include <SD_MMC.h>
#define SD SD_MMC
#endif
