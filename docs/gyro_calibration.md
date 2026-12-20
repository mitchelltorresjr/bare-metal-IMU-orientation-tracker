# GYROSCOPE RECALIBRATION

## Objective:
### Find the correct zero-rate offset & account for noise in the samples.

## Hardware & Setup
Using an L3GD20H Adafruit gyroscope
configured at +- 2000 dps, 200 Hz (70Hz cutoff)
SPI communication

Gyroscope connected via SPI to the MCU, resting on a flat surface.

## Calibration & Results
The gyroscope correctly responds to movement and changes its raw data depending on the way it is rotated. 
We first will read the raw data, calculate the offset via calculating the mean and measure for noise thru the sd. After that is complete,
we will apply the offset and read the new data produced to make sure it is in line with our target of x: 0, y: 0, and z: 0 at rest.
1000 samples will be run while the gyro is stationary and the mean will be taken

### RESULTS (pre-adjustment):
n = 1000

means: [ 41.959 -84.838   6.217]

std:   [1.38539489 1.97021725 1.99747616]

### RESULTS (post-adjustment):

n = 1000

means: [-1.162  2.152 -1.189]

std:   [1.50126313 2.57048711 2.17467607]


# LIMITATIONS
The gyro offsets have noticeably changed between days. This was the first documented measurement of data, but prior
undocumented measurements have recorded different offsets +- 10 dps.

# CONCLUSION
We were able to account for the offset, and we now implemented a gyro calibration at the start of every stm32 reset in order to keep
readings consistent between days.