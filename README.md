# Bare-Metal IMU Orientation Tracker

Bare metal 3D orientation tracker built 
with a six-axis IMU and a STM32F01RE MCU.

<img width="800" height="450" alt="Timeline1-ezgif com-video-to-gif-converter(1)" src="https://github.com/user-attachments/assets/75985a83-d2fb-4933-b5a0-b3860352a573" />

The system receives measurements from both the accelerometer and 
gyroscope using data-ready interrupts to trigger sampling via SPI, estimates orientation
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
- [X] complete project documentation
- [ ] use quaternions for angle calculations (addresses pitch issue)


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

```mermaid
flowchart TD
    A["Gyroscope & Accelerometer"]
    B["STM32 Firmware"]
    C["Sensor Calibration"]
    D["Measurement Processing"]
    E["Complementary Filter"]
    F["UART Transmission"]
    G["Python Application"]
    H["VPython 3D Visualization"]

    A -->|Data-ready interrupt| B
    B -->|Read raw measurements via SPI| C
    C --> D
    D --> E
    E -->|Orientation estimate| F
    F --> G
    G -->|Decode incoming packets| H
```

# Hardware & Wiring

Here, SCK, MISO, and MOSI are shared lines between the two IMUs.

| Signal | STM32 Pin | Description |
|:---|:---:|:---|
| SCK | `PA5` | SPI clock |
| MISO | `PA6` | Sensor-to-MCU data |
| MOSI | `PA7` | MCU-to-sensor data |
| Gyroscope CS | `PA4` | Gyroscope chip select |
| Accelerometer CS | `PA8` | Accelerometer chip select |
| Gyroscope DRDY | `PA1` | Gyroscope data-ready interrupt |
| Accelerometer INT1 | `PA0` | Accelerometer data-ready interrupt |
| UART TX | `PA2` | UART transmission |
| UART RX | `PA3` | UART reception |

Here is a visual of my setup. Ideally the boards should be level but I could not afford to put a proper apparatus together. UART2 is used, so UART's TX and RX pins are internal.

<img width="2880" height="2160" alt="image" src="https://github.com/user-attachments/assets/0e63654b-af4f-4f66-abb3-bb2b4954acf8" />

<img width="2503" height="2160" alt="image" src="https://github.com/user-attachments/assets/e7162542-8d7a-4386-9540-7db67f30f28e" />

<img width="2160" height="2880" alt="image" src="https://github.com/user-attachments/assets/3f5bff13-71fa-4800-bfa3-91e6cfc5e0a8" />



# Firmware Implementation

## Peripheral Configuration

I define each individual peripheral manually by declaring them as structures within C. Using the reference manual I find the register offsets and I order them appropriately. I then define the start of the structure as some label I can de-reference later to manually interact with each register. The software is a representation of the physical hardware that exists at specific addresses. I also make sure to declare these registers as volatile as they may change outside of the normal flow of execution (IE. Interrupts or hardware registers changing outside of regular execution flow).

## Interrupt Driven Sampling

Instead of constantly polling each IMU for data, I implemented interrupt driven sampling. This increases CPU efficiency and ensures measurements are retrieved only when new data is available, preventing duplicates. I enable the proper EXTI lines for interrupt signal transfer, receive the signal, and configure NVIC to interpret the signal correctly and direct the CPU to the vector table where I have two EXTI functions (0 & 1). These functions set a flag that my main.c checks. If the flag is 1, it should now sample the IMU in question.

## Timing and Calibration

We use a 32 bit timer TIM2 in order to measure elapsed time between samples, giving us our delta time. It is gathered from within the gyroscope's interrupt. Each timer count equates to 1 us since the timer is running off of a 16 MHz clock with a prescaler of 15 (16MHz/15+1 = 1MHz). This makes the conversion from timer ticks to seconds extremely easy and convenient. Integrating angular velocity over time will produce an estimate of angular displacement, however, integrating small measurement errors over time will cause an accumulated drift. In order to combat this, we do two things. 1. upon startup of the firmware, the gyroscope should be completely still upon which it will calibrate the bias of it's stationary X, Y, and Z values in order to get them as close to 0 as possible at rest (as would be expected of a gyroscope at rest), thus preventing some initial drift. 2. We fuse two sensors (the gyroscope and accelerometer) to correct drift almost entirely for roll and pitch.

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

UART Communication is used for both debugging as well as receiving measurements through a serial receiver. For the former, printf is configured to output onto a serial terminal, making it easy to identify WHO_AM_I registers or check register configurations. As for the latter, we use UART to transmit packets with our processed measurements over to Python, which then takes these packets and unpacks them, allowing them to be used as final measurements for input into Vpython. 

I gave UART an 115200 Baud rate and have Python scan for certain bytes in order for the program to recognize what kind of packet it is receiving. Depending on the packet, the program will use a different struct.unpack parameter in order to specify what type of data is coming in. In this case, the program I wrote takes in both raw gyroscope measurement packets as well as packets that hold the sensor fusion data.

Python is able to identify what packet holds which kind of data by first passing a conditional that says this is the start of a packet (if next_byte = 'xAA'. This is known as the synchronization byte), and then checking two other conditionals. It checks if the byte after next_byte is either x56 or x55. If it's x56, Python knows its receiving sensor fusion data. Otherwise, it's receiving raw gyro measurements.

### Packet Structure

| Packet Type | Header | Payload |
|---|---|---|
| Gyroscope | `0xAA 0x55` | X, Y, Z angular velocity, elapsed time (`dt`) |
| Sensor Fusion | `0xAA 0x56` | Roll, Pitch, Yaw |

The first byte (`0xAA`) is the synchronization byte, while the second byte identifies the packet type.

The program uses PySerial in order to act as a serial receiver. This is what allows for UART communications between the MCU and Python, thus allowing us to actually get our data to the visualization. This is done by simply passing the values into an update function's parameters that changes every time a new packet is sent, showing us in real time the change in roll, pitch, and yaw (as well as XYZ from the gyro alone).

# Experimental Results

## Drift Pre and Post Sensor Fusion

### Methodology

5 Trials for Pre and Post sensor fusion each. 10 trials total.

60 seconds per trial.
Gyroscope calibration performed at startup.

Sensor kept completely stationary.

Measurements recorded and plotted using R/ggplot2.

### Pre-Sensor Fusion

<img width="731" height="425" alt="Gyro X-axis Drift" src="https://github.com/user-attachments/assets/4d13ca60-d422-407e-8ec3-19a9490ed798" />
<img width="731" height="425" alt="Gyro Y-axis Drift" src="https://github.com/user-attachments/assets/ba2a5966-3681-45a8-95a5-9c799a755045" />
<img width="731" height="425" alt="Gyro Z-axis Drift" src="https://github.com/user-attachments/assets/ea76c3cd-2680-472b-90e0-9431df294309" />

Here we can see the way that the gyroscope's X, Y, and Z values drift over time. Please note that this is drift AFTER the gyro is calibrated at start up (see Timing and Calibration). 

We see a somewhat erratic drift depending on the trial, but the overarching pattern shows that the gyro consistently moves away from the baseline over the 60 second period, which is what we wished to avoid with calibration alone. Because the gyroscope relies on integrating angular velocity over time, small measurement errors can cause increasing drift in an axis.

### Post-Sensor Fusion

Sensor fusion dramatically reduces drift by combining the gyroscope's responsive measurements with the accelerometers gravity based tilt reference. Using these two sensors in tandem allows us to produce a great improvement in both Roll and Pitch reduction compared to our previous gyro-only integration.

The two spikes you see in the data likely come from outside interference and human error, as they only happen 3 times among all 10 trials near the start, around the time it's most likely to have been vibrated or moved somehow. The exact cause of the spikes was not conclusively determined, but this may be one explanation for them.
 
<img width="731" height="425" alt="Fusion Roll Drift" src="https://github.com/user-attachments/assets/40d25077-de9a-444e-a4b8-a4225ea78080" />

Roll seems to have a strange offset of about -6.95, which I attribute to the fact that both the accelerometer and gyroscope are attached to a breadboard at a slight angle.

<img width="731" height="425" alt="Fusion Pitch Drift" src="https://github.com/user-attachments/assets/1c4cbf38-0da7-401f-9506-aad859054e78" />

<img width="731" height="425" alt="Fusion Yaw Drift" src="https://github.com/user-attachments/assets/107ca713-765f-4489-b4a5-b103ccc6aa10" />

Unfortunately, an accelerometer cannot correct the drift of Yaw since gravity does not provide a reference for rotation about the vertical axis, so it drifts nonetheless. It relies solely on the gyroscope integration, which means the results change very little from the Pre-Sensor fusion measurements.

### Average Angular Drift After 60 Seconds

The following table compares the average absolute change in orientation
between gyroscope-only integration and sensor fusion across the recorded trials.

| Measurement | Gyroscope Only | Sensor Fusion |
|:---|:---:|:---:|
| Roll (X-axis) | 2.91° | 0.30° |
| Pitch (Y-axis) | 2.97° | 0.23° |
| Yaw (Z-axis) | 2.03° | 2.51° |

Values represent the average absolute difference between the initial
and final angle measurements across the recorded trials.

## 90 Degree Tilt Tests


### Methodology

3 Trials per Axis, with 2 retests for the Y axis. 11 Trials in total.

Each trial lasting about 14-17 seconds.

Calibration performed at startup.

Rough estimate of 90 degrees was used, so results may not be exact.

Measurements recorded and plotted using R/ggplot2.

### Tilt Test

This test evaluates the system's ability to estimate orientation when the IMU is tilted about 90 degrees about each axis.

Here we can see that tilting the board 90 degrees about each axis worked quite well. Each measurement seemed to approach an absolute value of about 85-100 degrees, which may be attributed to the fact that I had no 90 degree reference to work off of, alongside the fact that the boards are placed on a breadboard and already titled during testing.

<img width="731" height="425" alt="90deg_x_y_z" src="https://github.com/user-attachments/assets/4c50a9ea-f6df-4145-9212-6b078617bad0" />

### The Y Retests

During the Y test of the 90 degree tilt, I observed a large jump in the estimated roll angle (see Sensor Fusion). This occurs because the accelerometer based roll estimate becomes largely unstable as pitch approaches 90 degrees.

<img width="731" height="425" alt="90_in_y" src="https://github.com/user-attachments/assets/b7708044-586a-4323-b4c9-5e00eaae9d21" />

This issue was fixed by the method mentioned previously. Making the complementary filter I was using for the sensor fusion adaptive. That meant that as the pitch angle approached 90 degrees, it would solely rely on the gyroscope for measurement, mostly solving the issue and stunting the amount of change in roll.

These next two tests demonstrated the improvement in roll stability during the Y-axis tilt after the adaptive part of the filter was implemented, reducing the roll variation in the initial three Y-axis tests.

<img width="731" height="425" alt="90_in_y_post-fix" src="https://github.com/user-attachments/assets/95b7f403-db18-484b-83e6-949bc44090ba" />

# Limitations

Tracking orientation in 3D using a six-axis IMU comes with certain limitations. There are four main ones here that could be resolved through further experimentation, added sensors, or use of more advanced sensor fusion techniques. These could be explored during future development if need be.

1. Yaw Drift.

   
   Yaw drift is mainly corrected through the use of a magnetometer which this project lacks. Yaw is unable to be corrected using gravity as roll and pitch are, so it continues to accumulate drift. This may be a problem in certain applications but for a simple 3D visualization we can ignore this for now.

2. Linear Acceleration

   
   Fusing the accelerometer measurements with the gyroscope measurements introduces the possibility of linear acceleration effecting the tilt estimates of the apparatus. These tilt estimates may be unreliable when the apparatus experiences significant enough linear acceleration. In the short term, this can be corrected by switching to gyroscope only manipulation during periods of acceleration.

3. Gyroscope Bias

   
   Bias varies with temperature and other operating conditions in this project, so additional drift may be added depending on the design of the apparatus or how long the gyroscope has been running. We can account for this by reading the gyroscope's temperature bits and adjusting offset accordingly, but again, for this project, we omit this.

4. Orientation Singularities


   Roll estimation becomes questionable near vertical pitch angles (see Sensor Fusion) so a more advanced angle calculation may be used to avoid the issue. Rotating the board continuously also leads to high jumps in yaw. This is a limitation of the Euler angle representation and can be remedied via using quaternions to represent the 3D orientation.

# Build and Run

## Prerequisites

- ARM GNU Toolchain (arm-none-eabi-gcc)
- GNU Make
- ST-LINK (st-flash)
- Python 3.12
- STM32 NUCLEO-401RE via USB
- Configured six-axis IMU hardware

## Steps

### 1. Clone the repository
```
git clone https://github.com/mitchelltorresjr/bare-metal-IMU-orientation-tracker.git
cd bare-metal-IMU-orientation-tracker
```
### 2. Build the firmware
```
cd firmware
make
```

### 3. Flash the STM32
```
st-flash write firmware.bin 0x08000000
```

### 4. Setup Python

```
cd ../python

python -m venv .venv

.venv\Scripts\activate
```
Install dependencies
```
pip install -r requirements.txt
```

### 5. Run the Visualization
Connect your STM32 and make sure the serial port specified at the top of main.py (says COM__) matches your ST-LINK virtual COM port. In main.py, it is set to COM3

From there, you can simply launch the app by running main.py from within the python folder.

The app will display a cube and after a short calibration, the cube will begin to move according to how the apparatus is manipulated

NOTE: You should reset the STM32 firmware via the reset button on the MCU in order to recalibrate the system while the Python app is running. Keep the boards entirely still during this process. If nothing happens upon startup, simply hit the reset button and wait until the measurements appear on screen

Please make sure nothing but Python is trying to use the COM port. Close any serial monitors or receivers before running.














