stm32 firmware for fluid and gesture motion controller. bare metal using gyro and accelerometer

STM32F401RE, ADAFRUIT L3GD20H VIA SPI, ADAFRUIT LIS3DH VIA SPI

gyro rotation test of 90 degrees read about 90-104 degrees and settled around 103 (graph coming soon!)

using arm-none-eabi-gcc, flashing via clion terminal with makefile

roadmap:
- [X] write all essential drivers and register definitions (spi, gpio, uart, etc...)
- [X] integrate and calibrate gyro 
- [ ] integrate and calibrate accelerometer
- [ ] synthesize both sensors
- [ ] fluid sim linked to motion
- [ ] gesture detection
- [ ] gestures linked to fluid sim
