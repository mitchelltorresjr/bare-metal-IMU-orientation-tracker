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

Here, SCK, MISO, and MOSI are shared lines between the two IMUs.

| Signal | STM32 Pin | Description |
|--------|-----------|-------------|
| SCK      | PA5    | SPI clock |
| MISO     | PA6    | Sensor to MCU |
| MOSI     | PA7    | MCU to sensor |
| CS (Gyro)| PA4    | Gyroscope chip select |
| CS (Acc) | PA8    | Accelerometer chip select |
| DRDY     | PA1    | Gyroscope data-ready interrupt |
| INT1     | PA0    | Accelerometer data-ready interrupt |
| TX       | PA2    | UART transmission |
| RX       | PA3    | UART reception |

# Firmware Implementation

## Peripheral Configuration

I define each individual peripheral manually by declaring them as structures within C. Using the reference manual I find the register offsets and I order them appropriately. I then define the start of the structure as some label I can de-reference later to manually interact with each register. The software is a representation of the physical hardware that exists at specific addresses. I also make sure to declare these registers as volatile as they may change outside of the normal flow of execution (IE. Interrupts).

## Interrupt Driven Sampling

Instead of constantly polling each IMU for data, I implemented interrupt driven sampling. This increases CPU efficiency and ensures measurements are retrieved only when new data is available, preventing duplicates. I enable the proper EXTI lines for interrupt signal transfer, receive the signal, and configure NVIC to interpret the signal correctly and direct the CPU to the vector table where I have two EXTI functions (0 & 1). These functions set a flag that tells main it should now sample the IMU in question.

## Timing and Calibration

We use a 32 bit timer TIM2 in order to measure elapsed time between samples, giving us our delta time. It is gathered from within the gyroscope's interrupt. Each timer count equates to 1 us since the timer is running off of a 16 MHz clock with a prescaler of 15. This makes the conversion from timer ticks to seconds extremely easy and convenient. Integrating angular velocity over time will produce an estimate of angular displacement, however, integrating small measurement errors over time will cause an accumulated drift. In order to combat this, we do two things. 1. upon startup of the firmware, the gyroscope should be completely still upon which it will calibrate the offset of it's X, Y, and Z values in order to get them as close to 0 as possible at rest, thus preventing some initial drift. 2. We fuse two sensors (the gyroscope and accelerometer) to correct drift almost entirely for roll and pitch.

## Sensor Fusion

We combine gyroscope and accelerometer readings after processing their raw measurements by using a complementary filter to calculate roll and pitch. This filter makes it so we use 98% of the gyroscope's predicted angle while the accelerometer gives us a small 2% of its predicted angle to correct for drift since it has a reference for gravity that the gyroscope does not. This filter can be expressed as 

Theta = 0.98(Theta_prev + AngularVelocity * dt) + 0.02(Theta_accel)

The ratio can be selected as desired but 0.98 and 0.02 felt responsive while also combating the excessive drift from before. The drift of yaw could not be accounted for since we lack a magnetometer which accounts for rotation around the vertical axis (gravity alone cannot)

We calculate both gyroscope and accelerometer angles, gyroscope via dps * dt and the accelerometer
via its ability to measure gravity when stationary.

When rotating about the X-axis, the gravity disperses between the Z and Y axes. Looking at the sensor along the X-axis means we are working with Z and Y, and using basic trigonometry we can find the angle that the sensor is placed by looking at the inverse tangent of Y/Z.

For calculating Pitch we need to account for the combined magnitude of Y and Z by using the Pythagorean theorem
sqrt(Y^2 + Z^2) to find C, with -X being our B. We then again take the inverse tangent of both sides to find our pitch. We can't JUST use Z because rolling the sensor changes Z already. Using combined magnitude accounts for that. our atan2() function returns radians so we multiply by 57.2958 to convert it to degrees.

While collecting measurements I observed there was a problem when Pitch began to approach 90 degrees. The roll would suddenly shoot up because when pitch approaches 90 degrees, almost all of the gravity begins to fall on to the X-axis. Since roll is calculated using atan(Y,Z) noise from the sensor could change the angle greatly and cause it to jump in value. To combat this I implemented a conditional statement that says if the abs(accelPitch) >= 65.0 degrees, then only use the gyroscope's roll measurement from that point forward, essentially trading some drift correction for stability near vertical.


## UART Communication




