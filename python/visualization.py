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
            ccolor=color.white,
            box=False,
            line=False
        )
        self.angle_display = label(
            pos=vector(1.30 , 2, 0),
            text="ORIENTATION",
            height=16,
            color=color.white,
            box=False,
            line=False
        )


    def update(self, x_dps, y_dps, z_dps, x_angle, y_angle, z_angle, dt):
        self.cube.rotate(angle = radians(x_dps * dt),
                         axis = vector(1,0,0),)
        self.cube.rotate(angle = radians(y_dps * dt),
                         axis = vector(0,1,0),)
        self.cube.rotate(angle = radians(z_dps * dt),
                         axis = vector(0,0,1),)

        rate(1000)

        self.gyro_display.text = (
            f"gyroscope\n"
            f"X: {x_dps:.2f}°/s\n"
            f"Y: {y_dps:.2f}°/s\n"
            f"Z: {z_dps:.2f}°/s\n"
        )

        self.angle_display.text = (
            f"ORIENTATION\n"
            f"X: {x_angle:.2f}°\n"
            f"Y: {y_angle:.2f}°\n"
            f"Z: {z_angle:.2f}°"
        )