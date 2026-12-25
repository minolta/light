#pragma once

#include <cstdint>

#ifdef ARDUINO
#include <Arduino.h>
#endif

class Light
{
public:
  static constexpr uint8_t NO_PIN = 0xFF;

  // สร้างอ็อบเจกต์ Light และกำหนดค่าพิน เกณฑ์แสง ตัวจับเวลา และพินสถานะเริ่มต้น
  Light(uint8_t pinPir, uint8_t pinLed, int lightThreshold,
        unsigned long holdMs, uint8_t pinLight = A0,
        unsigned long detectDelayMs = 0, bool autoOpen = false,
        int autoOpenThreshold = -1, uint8_t pinStatus = D3);

  Light();
  // ตั้งค่าพินเริ่มต้นและปิดไฟ/พินสถานะก่อนเริ่มทำงาน
  void begin();
  // คืนค่าระดับแสงล่าสุดที่แคชไว้ (ไม่เรียก analogRead ซ้ำ)
  int getCachedLightLevel() const;
  // อ่านค่าระดับแสงปัจจุบันจากพินอะนาล็อก
  int readLightLevel();

  // ตรวจสอบว่าเซ็นเซอร์ PIR ตรวจจับคนได้หรือไม่
  bool isPersonDetected();

  // อัปเดตสถานะเซ็นเซอร์ ตัวจับเวลา สถานะไฟ และพินสถานะในแต่ละรอบลูป
  void update();

  // Setter สำหรับเปลี่ยนค่าระหว่างทำงาน
  // เปิด/ปิดโหมดเปิดไฟอัตโนมัติเมื่อแสงน้อยกว่ากำหนด (ไม่ต้องรอ PIR)
  void setAutoOpen(bool enabled);

  // เปลี่ยนเกณฑ์ระดับแสงเฉพาะของโหมด autoOpen (แยกจาก _threshold ของ PIR)
  void setAutoOpenThreshold(int threshold);

  // เปลี่ยนระยะเวลาเปิดไฟค้างหลังตรวจพบคนล่าสุด (หน่วยมิลลิวินาที)
  void setHoldTime(unsigned long holdMs);

  // เปลี่ยนค่าเกณฑ์ระดับแสงของโหมด PIR
  void setLightThreshold(int lightThreshold);
  void setLedpin(int ledpin);
  // เปลี่ยนพินอะนาล็อกที่ใช้อ่านค่าระดับแสง
  void setLightPin(uint8_t pinLight);
  // เปลี่ยนพินแสดงสถานะเมื่อตรวจจับคนได้ (ใช้ NO_PIN เพื่อปิดการใช้งาน)
  void setStatusPin(uint8_t pinStatus);

  // เปลี่ยนเวลาหน่วงก่อนเปิดไฟ (หน่วยมิลลิวินาที)
  void setDetectDelayMs(unsigned long delayMs);

  // เปลี่ยนเวลาหน่วงก่อนเปิดไฟ (หน่วยวินาที)
  void setDetectDelaySec(float delaySec);

  // Getter อ่านค่าปัจจุบัน
  // คืนค่าสถานะโหมด autoOpen ปัจจุบัน
  bool isAutoOpen() const;

  // คืนค่าเกณฑ์ระดับแสงของโหมด autoOpen ปัจุบัน
  int getAutoOpenThreshold() const;

  // คืนค่าระยะเวลาเปิดไฟค้างปัจจุบัน (หน่วยมิลลิวินาที)
  unsigned long getHoldTime() const;

  // คืนค่าเกณฑ์ระดับแสงของโหมด PIR ปัจจุบัน
  int getLightThreshold() const;

  // คืนค่าพินอะนาล็อกที่ใช้อ่านค่าระดับแสงปัจจุบัน
  uint8_t getLightPin() const;
  // คืนค่าพินแสดงสถานะการตรวจจับปัจจุบัน
  uint8_t getStatusPin() const;
  void setPIRpin(int p);
  int getPIRpin();
  // คืนค่าเวลาหน่วงก่อนเปิดไฟปัจจุบัน (หน่วยมิลลิวินาที)
  unsigned long getDetectDelayMs() const;

private:
  uint8_t _pinPir = D5;                    // พินดิจิทัลของเซ็นเซอร์ตรวจจับการเคลื่อนไหว (PIR)
  uint8_t _pinLed = D6;                    // พินเอาต์พุตสำหรับสั่งเปิด/ปิดไฟหรือ LED
  uint8_t _pinLight = A0;                  // พินอะนาล็อกสำหรับอ่านค่าระดับแสง (ค่าเริ่มต้น A0)
  uint8_t _pinStatus = D3;                 // พินเอาต์พุตแสดงสถานะเมื่อ PIR ตรวจจับคนได้ (ค่าเริ่มต้น D3)
  int _threshold = 200;                    // เกณฑ์ระดับแสงของโหมด PIR (ต่ำกว่าค่านี้ถือว่าแสงน้อย)
  int _autoOpenThreshold = 200;            // เกณฑ์ระดับแสงแยกเฉพาะของโหมด autoOpen
  unsigned long _holdMs = 5 * 60 * 1000;   // ระยะเวลาเปิดไฟค้างหลังตรวจพบคนล่าสุด (มิลลิวินาที)
  unsigned long _detectDelayMs = 5000;     // เวลาหน่วงที่ต้องตรวจพบคนต่อเนื่องก่อนเปิดไฟ (มิลลิวินาที)
  bool _autoOpen = false;                  // เปิดไฟอัตโนมัติทันทีเมื่อแสงน้อยกว่า _autoOpenThreshold โดยไม่ต้องรอ PIR
  int _cachedLightLv = 0;                  // ค่าระดับแสงล่าสุดที่อ่านและแคชไว้
  unsigned long _detectStartTime = 0;      // เวลา (ms) ที่เริ่มเข้าเงื่อนไขในรอบการหน่วงปัจจุบัน
  unsigned long _lastDetectTime = 0;       // เวลา (ms) ล่าสุดที่ตรวจพบคนในที่แสงน้อย
  bool _detecting = false;                 // สถานะว่ากำลังนับเวลาหน่วงก่อนเปิดไฟอยู่หรือไม่
  bool _ledOn = false;                     // สถานะปัจจุบันของไฟว่าเปิดอยู่หรือไม่
  bool _statusOn = false;                  // สถานะปัจจุบันของพินแจ้งเตือนการตรวจจับ
  unsigned long _lastLightRead = 0;
};