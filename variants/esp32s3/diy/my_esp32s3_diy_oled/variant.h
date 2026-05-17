#define HAS_GPS 0
#undef GPS_RX_PIN
#undef GPS_TX_PIN

#define USE_SH1107

#define I2C_SDA 3
#define I2C_SCL 2

#define HAS_NEOPIXEL
#define NEOPIXEL_COUNT 1
#define NEOPIXEL_DATA 38
#define NEOPIXEL_TYPE (NEO_GRB + NEO_KHZ800)

#define BUTTON_PIN 6
#define BUTTON_NEED_PULLUP

#define DISPLAY_FLIP_SCREEN

#define USE_SX1268

#define LORA_MISO 10
#define LORA_SCK  12
#define LORA_MOSI 11
#define LORA_CS   13

#define LORA_RESET 9
#define LORA_DIO1  7

#if defined(USE_SX1262) || defined(USE_SX1268)
#define SX126X_CS    LORA_CS
#define SX126X_DIO1  LORA_DIO1
#define SX126X_BUSY  8
#define SX126X_RESET LORA_RESET
#define SX126X_RXEN  17
#define SX126X_TXEN  18
#define SX126X_ANT_SW 17  // drive RXEN HIGH before init so E22 SPI is accessible
#define SX126X_MAX_POWER 22
#define SX126X_DIO3_TCXO_VOLTAGE 1.6
#define TCXO_OPTIONAL
#endif
