
# $\color{#00c853}{\text{LiDAR USB Connection}}$

D200 LiDAR ကို USB-to-TTL adapter နှင့် 4-pin connector ဖြင့်ချိတ်ပါ။

| Pin | LiDAR | USB-to-TTL | အကြောင်း |
|---:|---|---|---|
| 1 | PWR/RX | TX သို့မဟုတ် မတပ် | Speed control / RX |
| 2 | GND | GND | Ground |
| 3 | TX | RX | LiDAR radar data |
| 4 | VCC | 5V | 4.5–5.5V |

> [!IMPORTANT]
> TX ကို RX၊ RX ကို TX ဖြင့် ချိတ်ပါ။

## $\color{red}{\text{USB Device Check}}$

```bash
lsusb
ls /dev/ttyUSB*
```

CP210x adapter အသုံးပြုပါက `10c4:ea60` နှင့် `/dev/ttyUSB0` တို့ကို တွေ့နိုင်သည်။

## $\color{red}{\text{ROS2 Rviz Test}}$

```bash
mkdir -p ~/ldlidar_ws/src
cd ~/ldlidar_ws/src
git clone https://github.com/ldrobotSensorTeam/ldlidar_sl_ros2.git

cd ~/ldlidar_ws
source /opt/ros/humble/setup.bash
colcon build

source ~/ldlidar_ws/install/setup.bash
ros2 launch ldlidar_sl_ros2 viewer_ld14p.launch.py
```

References:

- [D200 LiDAR Kit](./d200_lidar_kit.md)
- [Waveshare D200 LiDAR Kit Wiki](https://www.waveshare.com/wiki/D200_LiDAR_Kit)
