# $\color{#00c853}{\text{D200 LiDAR Kit}}$

D200 LiDAR Kit သည် LDROBOT LD14P triangular LiDAR ကိုအခြေခံထားသော 360-degree 2D LiDAR kit ဖြစ်ပြီး UART serial communication အသုံးပြုသည်။

## $\color{red}{\text{Main Specifications}}$

- Triangulation ranging technology
- 360-degree scanning
- 4000 Hz measurement frequency
- 6 Hz default scan frequency
- 230400 UART baud rate
- 5V supply
- 0.1 to 8 m measuring range
- Laser safety: FDA Class 1

## $\color{red}{\text{Hardware and Protocol Notes}}$

- D200 uses a 1.25 mm 4-pin horizontal connector.
- Pin assignments are PWR/RX, GND, TX, and VCC.
- Default communication interface is UART at 230400 baud.
- Measurement packets begin with `0x54 0x2C`.
- Each packet contains 12 measurement points with distance and signal-strength values.
- Point angles are interpolated between the packet start and end angles.

## $\color{red}{\text{Documentation}}$

- [Waveshare D200 LiDAR Kit Wiki](https://www.waveshare.com/wiki/D200_LiDAR_Kit) - hardware wiring, dimensions, UART protocol, viewer software, and SDK resources.
- [LD14P Development Manual](https://files.waveshare.com/upload/9/99/LD14P_Development_Manual.pdf) - LD14P official development manual mirrored by Waveshare.
- [LDROBOT LD14P Datasheet](https://www.ldrobot.com/images/2023/03/02/LDROBOT_LD14P%20DataSheet_CN_v0.4_Wlmrp6QT.pdf) - official LD14P Chinese datasheet.
- [LDROBOT ldlidar_sl_ros2](https://github.com/ldrobotSensorTeam/ldlidar_sl_ros2) - official ROS2 SDK and launch examples for LD14/LD14P.
- [D200 Python Example](https://github.com/Poly-Mentor/D200-LiDAR-python) - independent Python packet decoder and CSV export example.
- [Awesome 2D LiDAR](https://github.com/kaiaai/awesome-2d-lidars) - LD14P/D200 comparison and additional hardware references.

## $\color{red}{\text{Resources}}$

- [CP210x USB-to-UART Driver](https://files.waveshare.com/upload/6/63/CP210x_Universal_Windows_Driver.zip)
- [LdsPointCloudViewer x64](https://files.waveshare.com/upload/3/37/X64.zip)
- [LD14 STEP Model](https://files.waveshare.com/upload/9/98/LD14.zip)

References:

- [D200 LiDAR Kit README](./d200_lidar_kit.md)
- [D200 LiDAR Kit Wiki](https://www.waveshare.com/wiki/D200_LiDAR_Kit)
- [LDROBOT ldlidar_sl_ros2](https://github.com/ldrobotSensorTeam/ldlidar_sl_ros2)