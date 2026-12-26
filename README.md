# Bare-Metal IMU Orientation Tracker

Bare metal 3D orientation tracker built 
with a six-axis IMU and a STM32FO1RE MCU.

The system receives measurements from both the accelerometer and 
gyroscope via interrupt-driven SPI data transfer, estimates orientation
using a complementary filter, and transfers data via UART to a Python app
for 3D visualization.

The firmware is developed in bare-metal C without
vendor-provided hardware abstraction libraries.

## Features

- Bare-metal STM32 firmware written in C
- Register level UART and SPI communication
- Interrupt driven IMU sampling
- Hardware timer (TIM2) as representation of elapsed time
- Gyroscope Bias calibration
- Complementary filtering for roll and pitch
- Relative yaw estimation via gyroscope
- Real-time 3D visualization via vpython
- Experimental evaluation of orientation accuracy and drift

## Technologies

### Hardware
- STM32F401RE
- LIS3DH (Accelerometer)
- L3GD20H (Gyroscope)

### Peripherals
- SPI
- GPIO
- USART
- EXTI
- NVIC
- RCC
- TIM

### Languages
- C
- Python
- R (for graph creation)

### Tools and Libraries
- VPython
- ggplot2
- Make
- ARM GNU Toolchain
- Putty (for early debugging)

## Development milestones:
- [X] write all essential drivers and register definitions (spi, gpio, uart, etc...)
- [X] integrate and calibrate gyro
- [X] visualization works with gyro
- [X] integrate accelerometer
- [X] implement sensor fusion
- [X] complete visualization with both sensors
- [ ] complete project documentation

# System Architecture 

There are three main components to this system, those being: the IMU sensors, 
the STM32 firmware, and the Python visualization.

IMU sensors: From these we receive our angular velocity and acceleration measurements. 
These measurements are transferred via SPI and the IMU is configured within the STM32 firmware via SPI.

STM32 firmware: Here is where we control the flow of data, create structures that represent MCU registers, and 
configure those registers (registers both on the MCU and in each IMU) in order to interpret the data coming out of the IMUs. 
It also does the calculations for the raw sensor measurements received, as well as transfer those processed values to Python for visualization. 
the two sensors are fully fused before reaching Python.

Python Application: Here we process the packets we received from the firmware via UART and pass those values 
to the visualizer that responds in real time to the movement of the gyroscope and accelerometer.

## Flow of Data

The STM32 firmware handles sensor acquisition and orientation estimation
thru sensor fusion. Python handles decoding the packets it receives and passing
them into the visualization

Gyroscope & Accelerometer
          |
          | Data-ready interrupt
          v
     STM32 Firmware
          |
          | Read raw measurements via SPI
          v
     Sensor Calibration
          |
          v
     Measurement Processing
          |
          v
     Complementary Filter
          |
          | Orientation estimate
          v
     UART Transmission
          |
          v
     Python Application
          |
          | Decode incoming packets
          v
     VPython 3D Visualization


# Hardware & Wiring
## Hardware Wiring

| Signal | STM32 Pin | Description |
|--------|-----------|-------------|
| SCK      |        | SPI clock |
| MISO     |        | Sensor to MCU |
| MOSI     |        | MCU to sensor |
| CS (Gyro)|        | Gyroscope chip select |
| CS (Acc) |        | Accelerometer chip select |
| DRDY     |        | Gyroscope data-ready interrupt |
| INT1     |        | Accelerometer data-ready interrupt |
| TX       |        | UART transmission |
| RX       |        | UART reception |

