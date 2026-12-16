# $\color{#00c853}{\text{LiDAR with ESP32}}$

ESP32-S3 ဖြင့် D200/LD14P ကို UART data receive လုပ်နိုင်သည်။

## $\color{red}{\text{Wiring}}$

| D200 Pin | ESP32-S3 |
|---|---|
| Pin 1 PWR/RX | GND (internal 6 Hz mode) |
| Pin 2 GND | GND |
| Pin 3 TX | GPIO18 RX |
| Pin 4 VCC | 5V, 4.5–5.5V |

> [!IMPORTANT]
> LiDAR TX နှင့် ESP32 RX ကိုသာ ချိတ်ပါ။ 3.3V logic ဖြစ်သည်။

## $\color{red}{\text{Arduino IDE}}$

- Board: `ESP32S3 Dev Module`
- Port: `/dev/ttyACM0`
- USB CDC On Boot: `Enabled`
- Flash Mode: `QIO 80MHz`
- Flash Size: `16MB (128Mb)`
- PSRAM: `OPI PSRAM`
- Upload Speed: `921600`

Upload ပြီးလျှင် Serial Monitor baud ကို `115200` ထားနိုင်သည်။

LiDAR UART data baud သည် `230400` ဖြစ်သည်။ ESP32 UART ကို:

```cpp
Serial2.begin(230400, SERIAL_8N1, 18, -1);
```

Upload ပြီးတိုင်း RST/EN ခလုတ်ကို တစ်ချက်နှိပ်နိုင်သည်။

References:

- [D200 LiDAR Kit](./d200_lidar_kit.md)
- [Waveshare D200 LiDAR Kit Wiki](https://www.waveshare.com/wiki/D200_LiDAR_Kit)
