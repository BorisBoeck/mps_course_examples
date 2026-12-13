# mps11_stm32_spi_ssd1306

Minimal reference for NUCLEO-F303K8 + SSD1306 128x64 OLED, 4-wire SPI.

Connections:
- D13 / PB3  -> Clock / SCLK
- D11 / PB5  -> MOSI / SDIN
- D10 / PA11 -> CS
- D4  / PB7  -> DC
- D5  / PB6  -> RES
- GND -> GND

CubeMX:
- SPI1 Master, 8 bit, MSB first, CPOL Low, CPHA 1st edge, software NSS.
- PB3 = SPI1_SCK, PB5 = SPI1_MOSI.
- PA11 = DISPLAY_CS, PB7 = DISPLAY_DC, PB6 = DISPLAY_RES.
- Choose an SCLK safely below 10 MHz (for example 4 MHz).

Call app_init() after MX_GPIO_Init() and MX_SPI1_Init().
