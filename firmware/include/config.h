
#define DEVICE_NAME "al's Clock"

// THEME (?)
#define BG_COLOR    TFT_BLACK
#define TEXT_COLOR  TFT_WHITE
#define ACCENT_COLOR TFT_CYAN

// TFT PINS DISPLAY
#define TFT_SPI_MODE  3 // SPI mode (0-3) for the display, you can change this based on your display's requirements
#define TFT_SCK_PIN   7 // SCLK pin for SPI communication with the display
#define TFT_MOSI_PIN  6 // MOSI pin for SPI communication with the display
#define TFT_MISO_PIN -1 // MISO pin for SPI communication with the display (set to -1 if not used)
#define TFT_DC_PIN    3 // DC/RS pin for the display
#define TFT_CS_PIN   -1 // CS pin for the display (set to -1 if not used)
#define TFT_RST_PIN  10 // Reset pin for the display (set to -1 if not used)
#define TFT_FREQ_WRITE 20000000 // SPI write frequency for the display (20MHz is common, but check your display's datasheet)
#define TFT_FREQ_READ 16000000 // SPI read frequency for the display (16MHz is common, but check your display's datasheet)

// I2C PINS
#define I2C_SDA_PIN 8 
#define I2C_SCL_PIN 9