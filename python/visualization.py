from string import whitespace

from vpython import *



class OrientationVisualizer:
    def __init__(self):
        scene.title = "STM32 Orientation Tracker"
        scene.width = 1200
        scene.height = 800
        scene.background = color.black

        self.cube = box(pos = vector(0,0,0),
                        size = vector(2,2,2),
                        color = color.cyan)
        self.gyro_display = label(
            pos=vector(2, 2, 0),
            text="gyroscope",
            height=16,
            color=color.white,
            box=False,
            line=False
        )
        self.angle_display = label(
            pos=vector(1 , 2, 0),
            text="ORIENTATION",
            height=16,
            color=color.white,
            box=False,
            line=False
        )
        self.fusion_display = label(
            pos=vector(-2, -2, 0),
            text="FUSION R/P/Y",
            height=16,
            color=color.white,
            box=False,
            line=False
        )


    def update(self, roll, pitch, yaw, x_dps, y_dps, z_dps, x_angle, y_angle, z_angle, dt):

        if roll is not None and pitch is not None and yaw is not None:
            r = radians(roll)
            p = radians(pitch)
            y = radians(yaw)

            # Rotation matrix: ZYX convention
            self.cube.axis = vector(
                cos(y) * cos(p),
                sin(y) * cos(p),
                -sin(p)
            )

            self.cube.up = vector(
                cos(y) * sin(p) * sin(r) - sin(y) * cos(r),
                sin(y) * sin(p) * sin(r) + cos(y) * cos(r),
                cos(p) * sin(r)
            )

            self.fusion_display.text = (
                f"FUSION R/P/Y\n"
                f"roll: {roll:.2f}°s\n"
                f"pitch: {pitch:.2f}°s\n"
                f"yaw: {yaw:.2f}°s\n"
            )

        if roll is None or pitch is None or yaw is None:
            self.gyro_display.text = (
                f"gyroscope\n"
                f"X: {x_dps:.2f}°/s\n"
                f"Y: {y_dps:.2f}°/s\n"
                f"Z: {z_dps:.2f}°/s\n"
            )

            self.angle_display.text = (
                f"ORIENTATION (gyro)\n"
                f"X: {x_angle:.2f}°\n"
                f"Y: {y_angle:.2f}°\n"
                f"Z: {z_angle:.2f}°"
            )