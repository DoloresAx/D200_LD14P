ls /dev/ttyACM* /dev/ttyUSB*

Platform IO SetUp

PlatformIO Home မှာ New Project ကိုနှိပ်ပြီး -
- Name: lidar_w_esp32_test
- Board: Espressif ESP32-S3-DevKitC-1
- Framework: Arduino

D200 Pin	ESP32-S3
Pin 1 PWR/RX	GND (internal 6 Hz mode) (ESP ground)
Pin 2 GND	GND (ESP Ground)
Pin 3 TX	GPIO18 RX (ESP)
Pin 4 VCC	5V, 4.5–5.5V ( USB to TTL 5V )

Commom Ground - ESP - USB to TTL Ground 

Step 1: Lidar Raw Data Receive

Step 2: Angle, Distance, Intensity


Step 3: 360° scan buffer

- Packet CRC စစ်ဆေးခြင်း
- 12 points ကို decode လုပ်ခြင်း
- 360° buffer ထဲသို့ သိမ်းခြင်း
- 0° ဖြတ်သွားတဲ့အခါ revolution အသစ်သတ်မှတ်ခြင်း
- Scan တစ်ပတ်ပြည့်တဲ့အခါ CSV data ထုတ်ခြင်း

Step 4: