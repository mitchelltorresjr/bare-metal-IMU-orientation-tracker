stm32 firmware for IMU. bare metal using gyro and accelerometer

STM32F401RE, ADAFRUIT L3GD20H VIA SPI, LIS3DH VIA SPI

using arm-none-eabi-gcc, flashing via clion terminal with makefile

roadmap:
- [X] write all essential drivers and register definitions (spi, gpio, uart, etc...)
- [X] integrate and calibrate gyro
- [X] visualization works with gyro
- [X] integrate accelerometer
- [ ] synthesize both sensors
- [ ] complete visualization with both sensors
