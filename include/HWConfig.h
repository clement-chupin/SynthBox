#pragma once
// The key grid as crdToIdx() indexes it: (4 - row) * 8 + (7 - col), row 4 = the function buttons (src/Leds.cpp).
#define KBD_GRID_IDX 40
#ifdef GRVEP_HWV2
// ============================================================================
// HWV2 = the second prototype, the friend's GRV-mini (Waveshare ESP32-S3-Pico, 2 MB PSRAM). Pins read from
// SevenistSynth_RitualMachine/framework/boards/esp32/board_pins.h (its "HWV2" block, from the PCB file).
// What each part does in GrvEP: structure/HWV2_PLAN.md and include/board_hwv2.h.
// ============================================================================
#define NUM_LEDS 35                 // the chain: K4..K1, volume, VU meter 5..10, indicator 11, function row 12..15, R2 R3 R1, the 4x4
#define LED_SLOTS (NUM_LEDS + 1)    // leds[NUM_LEDS] is a slot no LED shows (a key of the virtual 4x8 grid off the visible page)
#define BRIGHTNESS 50
#define LED_DATA_PIN GPIO_NUM_16    // WS2812B, colour order GRB
// Analog mux (16 channels: the 8 pots, the joystick, PLAY and B1-B3, the power switch + battery). Rev A: COM needs the wire to GP9 (bodge 4).
#define MUX_S0      GPIO_NUM_37
#define MUX_S1      GPIO_NUM_36
#define MUX_S2      GPIO_NUM_40
#define MUX_S3      GPIO_NUM_39
#define MUX_COM     GPIO_NUM_9
// Soft power: PWR_EN high keeps the supply on; the switch is read with the battery on mux channel 7.
#define PWR_ON_EN   GPIO_NUM_10
// I2C: the key scanner (CH32V006 at 0x42) and the ES8388 codec (0x10)
#define HW_I2C_SDA  13
#define HW_I2C_SCL  14
#define HW_SCANNER_ADDR 0x42
#define HW_CODEC_ADDR   0x10
// The screen: GMT177-10, 1.77" 128 x 160 TFT (ST7735S) on SPI; CS tied low, no reset line on rev A
#define LCD_SCK     42
#define LCD_SDA     41
#define LCD_DC      1
#define LCD_RST     -1
// I2S to the ES8388: the ESP32 is the master and makes MCLK (256 fs); Philips format
#define I2S_MCK  GPIO_NUM_15
#define I2S_BCK  GPIO_NUM_17
#define I2S_DOUT GPIO_NUM_18        // the codec's DSDIN
#define I2S_LRCK GPIO_NUM_33
#define I2S_DIN  GPIO_NUM_34        // the codec's ASDOUT: the audio input (line in / mic)
#define SPK_SD   GPIO_NUM_35        // LM4871 shutdown: HIGH = off, LOW = on
// SD card: 4-bit SDMMC
#define SD_CLK  5
#define SD_CMD  6
#define SD_D0   2
#define SD_D1   4
#define SD_D2   8
#define SD_D3   7
#else
#define LED_SLOTS NUM_LEDS
#define NUM_LEDS 36
#define BRIGHTNESS 50

//multiplexer Pin Config
#define MUX_S0      GPIO_NUM_18
#define MUX_S1      GPIO_NUM_33
#define MUX_S2      GPIO_NUM_35
#define MUX_S3      GPIO_NUM_34
#define MUX_COM     GPIO_NUM_4

//soft power-off system Pin Config
#define PWR_ON_EN   GPIO_NUM_6
#define PWR_SENSE   GPIO_NUM_12

//Keyboard Pin Config
#define KBDSDA      GPIO_NUM_42
#define KBDSCL      GPIO_NUM_41
#define LED_DATA_PIN GPIO_NUM_14

//OLED Pin Config
#define OLEDSDA     GPIO_NUM_38
#define OLEDSCL     GPIO_NUM_39

//Joystick Pin Config
#define JOYY GPIO_NUM_1
#define JOYX GPIO_NUM_2
#define JOYSW GPIO_NUM_40

// I2S Audio (PCM5102A DAC + MAX98357A speaker amp)
#define I2S_MCK  GPIO_NUM_10  // Master clock (was incorrectly called SCK)
#define I2S_BCK  GPIO_NUM_9   // Bit clock
#define I2S_DOUT GPIO_NUM_8   // Data out
#define I2S_LRCK GPIO_NUM_7   // Left/Right clock (word select)
#define I2S_XSMT GPIO_NUM_13  // PCM5102A soft mute (HIGH=unmute)
#define SPK_SD   GPIO_NUM_5   // MAX98357A shutdown (HIGH=enabled)

//SD Card SPI Pin Config
#define SD_MOSI GPIO_NUM_36
#define SD_SCLK GPIO_NUM_15
#define SD_MISO GPIO_NUM_16
#define SD_CS   GPIO_NUM_37
#endif  // GRVEP_HWV2
