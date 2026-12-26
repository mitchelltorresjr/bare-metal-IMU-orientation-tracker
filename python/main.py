import serial
import struct
from visualization import OrientationVisualizer
import time



ser = serial.Serial(
    port = "COM3",
    baudrate = 115200,
    timeout = 1

)

print("connected to stm32")

x_angle = 0.0
y_angle = 0.0
z_angle = 0.0
roll = 0.0
pitch = 0.0
yaw = 0.0


visualizer = OrientationVisualizer()
start_time = time.perf_counter()
while True:
    data = ser.read(1)
    if data == b'\xAA':
        next_byte = ser.read(1)

        if next_byte == b'\x56':
            #print("packet found")

            payload = ser.read(12)
            if len(payload) == 12:
                #print("complete payload")
                roll, pitch, yaw, = struct.unpack('<fff', payload)



                #print(yaw)
                #elapsed = time.perf_counter() - start_time
                #print(f"90_in_yRETEST2,{elapsed:.3f},{roll:.6f},{pitch:.6f},{yaw:.6f}")

                visualizer.update(roll, pitch, yaw,
                                 None, None, None,
                                  None, None, None,
                                None
                                  )

        elif next_byte == b'\x55':
            payload = ser.read(10)

            if len(payload) == 10:
                #print("complete payload")
                x, y, z, dt_us = struct.unpack('<hhhI', payload)
                dt = dt_us/1000000

                x_dps = x * 0.070
                y_dps = y * 0.070
                z_dps = z * 0.070

                x_angle +=  x_dps * dt
                y_angle += y_dps * dt
                z_angle += z_dps * dt

                visualizer.update(None, None, None,
                     x_dps, y_dps, z_dps,
                     x_angle, y_angle, z_angle,
                     dt
                 )

               # print(x_angle,y_angle,z_angle, dt)

        #elif next_byte == b'\x57':
