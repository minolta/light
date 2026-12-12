# Light Controller (`Light` Class)

โมดูลควบคุมการเปิด-ปิดไฟหรือ LED อัตโนมัติสำหรับไมโครคอนโทรลเลอร์ (รองรับ **ESP8266** และบอร์ดตระกูล Arduino) บน **PlatformIO** โดยใช้เซ็นเซอร์ตรวจจับการเคลื่อนไหว (**PIR**) ร่วมกับเซ็นเซอร์วัดระดับแสงแบบอะนาล็อก (**LDR / Light Sensor**) พร้อมตัวหน่วงเวลาก่อนเปิดไฟ (`detectDelay`) และตัวตั้งเวลาเปิดค้าง (`holdMs`) แบบ non-blocking

## คุณสมบัติเด่น

* **ควบคุมตามสถานการณ์จริง:** เปิดไฟเมื่อตรวจพบคน (`PIR == HIGH`) และระดับแสงต่ำกว่าเกณฑ์ที่ตั้งไว้ (`lightLv < _threshold`)
* **หน่วงเวลาก่อนเปิดไฟ (`detectDelay`):** ต้องตรวจจับคนในที่แสงน้อยต่อเนื่องครบตามเวลาที่กำหนดก่อนจึงจะเปิดไฟ ช่วยลดสัญญาณรบกวนหรือการเปิดไฟจากคนเดินผ่านแวบเดียว และรีเซ็ตการนับใหม่หากสัญญาณขาดช่วงก่อนครบเวลา
* **เปิดค้างและรีเซ็ตอัตโนมัติ (`holdMs`):** ค้างสถานะไฟไว้ตามเวลาที่กำหนดนับจากจังหวะล่าสุดที่เข้าเงื่อนไข และดับไฟอัตโนมัติเมื่อครบเวลา
* **ปรับค่าระหว่างทำงานได้:** เปลี่ยนระยะเวลาเปิดค้าง เกณฑ์ระดับแสง พินอ่านค่าแสง และเวลาหน่วงก่อนเปิดไฟได้ทันทีผ่าน Setter Methods
* **รองรับ Unit Test (Unity):** ทดสอบได้ทั้งแบบ Native บนเครื่องคอมพิวเตอร์ และบนบอร์ด ESP8266 จริงผ่าน PlatformIO

## โครงสร้างโปรเจกต์

```text
.
├── include/
│   └── Light.h
├── src/
│   ├── Light.cpp
│   └── main.cpp
├── test/
│   └── test_light/
│       └── test_main.cpp
├── platformio.ini
└── README.md
```

## การตั้งค่า PlatformIO (`platformio.ini`)

```ini
[env:d1_mini]
platform = espressif8266
board = d1_mini
framework = arduino
monitor_speed = 115200

[env:native]
platform = native
test_build_src = no
```

## ตัวอย่างการใช้งาน (`src/main.cpp`)

```cpp
#include <Arduino.h>
#include "Light.h"

// พารามิเตอร์: pinPir=D5, pinLed=D6, lightThreshold=400, holdMs=5000, pinLight=A0, detectDelayMs=2000
Light light(D5, D6, 400, 5000, A0, 2000);

void setup() {
  Serial.begin(115200);
  light.begin();
}

void loop() {
  light.update();

  // ตัวอย่างเปลี่ยนค่าระหว่างทำงานผ่าน Serial Monitor
  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == 'd') {
      light.setDetectDelaySec(3.0f); // หน่วงก่อนเปิดไฟ 3 วินาที
    } else if (cmd == '0') {
      light.setDetectDelayMs(0);     // เปิดไฟทันทีเมื่อเข้าเงื่อนไข
    } else if (cmd == 't') {
      light.setHoldTime(10000);      // เปิดค้าง 10 วินาที
    } else if (cmd == 'l') {
      light.setLightThreshold(250);  // เปลี่ยนเกณฑ์ระดับแสงเป็น 250
    } else if (cmd == 'p') {
      light.setLightPin(A0);         // ตั้งพินอ่านค่าแสงเป็น A0
    }
  }
}
```

## รายการ Method ใน `Light.h`

| Method | คำอธิบาย |
| :--- | :--- |
| `Light(pinPir, pinLed, lightThreshold, holdMs, pinLight = A0, detectDelayMs = 0)` | สร้างอ็อบเจกต์และกำหนดค่าเริ่มต้น |
| `begin()` | ตั้งค่าโหมดพิน (`INPUT` / `OUTPUT`) และปิดไฟเริ่มต้น |
| `readLightLevel()` | อ่านค่าระดับแสงปัจจุบันจากพินอะนาล็อก |
| `isPersonDetected()` | ตรวจสอบว่าตรวจพบคนหรือไม่ (`true` เมื่อเป็น `HIGH`) |
| `update()` | อัปเดตสถานะเซ็นเซอร์ ตัวจับเวลา และสถานะไฟในแต่ละรอบของ `loop()` |
| `setHoldTime(holdMs)` | เปลี่ยนระยะเวลาเปิดไฟค้าง (หน่วยมิลลิวินาที) |
| `setLightThreshold(lightThreshold)` | เปลี่ยนค่าเกณฑ์ระดับแสงที่ยอมให้เปิดไฟ |
| `setLightPin(pinLight)` | เปลี่ยนพินอะนาล็อกสำหรับอ่านระดับแสง |
| `setDetectDelayMs(delayMs)` | เปลี่ยนเวลาหน่วงก่อนเปิดไฟ (หน่วยมิลลิวินาที) |
| `setDetectDelaySec(delaySec)` | เปลี่ยนเวลาหน่วงก่อนเปิดไฟ (หน่วยวินาที) |
| `getHoldTime()` | อ่านค่าเวลาเปิดไฟค้างปัจจุบัน (หน่วยมิลลิวินาที) |
| `getLightThreshold()` | อ่านค่าเกณฑ์ระดับแสงปัจจุบัน |
| `getLightPin()` | อ่านค่าพินอ่านระดับแสงปัจจุบัน |
| `getDetectDelayMs()` | อ่านค่าเวลาหน่วงก่อนเปิดไฟปัจจุบัน (หน่วยมิลลิวินาที) |

## การคอมไพล์และการรันเทสต์

```bash
# คอมไพล์เฟิร์มแวร์สำหรับ ESP8266 (D1 Mini)
pio run -e d1_mini

# อัปโหลดเฟิร์มแวร์ขึ้นบอร์ด
pio run -e d1_mini -t upload

# รัน Unit Test แบบ Native บนเครื่อง (ไม่ต้องต่อบอร์ด)
pio test -e native

# รัน Unit Test บนบอร์ด ESP8266
pio test -e d1_mini
```

## ข้อควรระวังสำหรับ ESP8266

* **ระดับแรงดัน GPIO:** ขา GPIO ของ ESP8266 ทำงานที่ระดับ `3.3V` ระวังการจ่ายแรงดันเกินจากโมดูลภายนอก และหลีกเลี่ยงพินที่มีผลต่อการบูต (`GPIO0`, `GPIO2`, `GPIO15`) หากไม่จำเป็น
* **ขา ADC (`A0`):** ESP8266 มีขา ADC หลักเพียงพินเดียวคือ `A0` ควรคาลิเบรตค่า `lightThreshold` จากค่าที่อ่านได้จริงในสภาพแสงของพื้นที่ติดตั้ง