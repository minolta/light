#include "Light.h"

Light::Light(uint8_t pinPir, uint8_t pinLed, int lightThreshold,
             unsigned long holdMs, uint8_t pinLight,
             unsigned long detectDelayMs)
{
  _pinPir = pinPir;
  _pinLed = pinLed;
  _threshold = lightThreshold;
  _holdMs = holdMs;
  _pinLight = pinLight;
  _detectDelayMs = detectDelayMs;
}
Light::Light()
{
}
void Light::setLedpin(int p)
{
  _pinLed = p;
}
void Light::setPIRpin(int p)
{
  _pinPir = p;
}
int Light::getPIRpin()
{
  return _pinPir;
}
void Light::begin()
{
  pinMode(_pinPir, INPUT);
  pinMode(_pinLed, OUTPUT);
  digitalWrite(_pinLed, LOW);
  _detecting = false;
  _ledOn = false;
}

int Light::readLightLevel()
{
  return analogRead(_pinLight);
}

bool Light::isPersonDetected()
{
  return digitalRead(_pinPir) == HIGH;
}

void Light::setHoldTime(unsigned long holdMs)
{
  _holdMs = holdMs;
}

void Light::setLightThreshold(int lightThreshold)
{
  _threshold = lightThreshold;
}

void Light::setLightPin(uint8_t pinLight)
{
  _pinLight = pinLight;
}

void Light::setDetectDelayMs(unsigned long delayMs)
{
  _detectDelayMs = delayMs;
  if (_detectDelayMs == 0)
  {
    _detecting = false;
  }
}

void Light::setDetectDelaySec(float delaySec)
{
  if (delaySec <= 0.0f)
  {
    setDetectDelayMs(0);
    return;
  }
  setDetectDelayMs(static_cast<unsigned long>(delaySec * 1000.0f));
}

unsigned long Light::getHoldTime() const
{
  return _holdMs;
}

int Light::getLightThreshold() const
{
  return _threshold;
}

uint8_t Light::getLightPin() const
{
  return _pinLight;
}

unsigned long Light::getDetectDelayMs() const
{
  return _detectDelayMs;
}

int Light::getCachedLightLevel() const
{
  return _cachedLightLv;
}

// อัปเดตสถานะเซ็นเซอร์ ตัวจับเวลา และสถานะไฟในแต่ละรอบของ loop()
void Light::update()
{
  bool person = isPersonDetected(); // ตรวจจับการเคลื่อนไหว
  unsigned long now = millis();     // เวลาปัจจุบัน (ms)

  // อ่านค่าพินอะนาล็อกเฉพาะเมื่อครบระยะเว้น (ทุก 100 ms) เพื่อลดการเรียก analogRead ถี่เกินไป
  if (_lastLightRead == 0 || (now - _lastLightRead >= 100))
  {
    _cachedLightLv = readLightLevel();
    _lastLightRead = now;
  }

  // เงื่อนไขที่ต้องการเปิดไฟ: พบคน และระดับแสงต่ำกว่าเกณฑ์ที่กำหนด
  bool triggerCondition = person && (_cachedLightLv <= _threshold);

  if (triggerCondition)
  {
    // // เริ่มจับเวลาหน่วงเมื่อเพิ่งเข้าเงื่อนไขในรอบใหม่
    // if (!_detecting)
    // {
    //   _detectStartTime = now;
    //   _detecting = true;
    // }

    // // ครบเวลาหน่วงที่กำหนดให้คนอยู่ใกล้ต่อเนื่องก่อนเปิดไฟหรือยัง
    // if (now - _detectStartTime >= _detectDelayMs)
    // {
    _lastDetectTime = now; // เริ่มนับเวลาเปิดค้าง (_holdMs) ใหม่จากจังหวะนี้

    digitalWrite(_pinLed, HIGH); // เปิดหรือคงสถานะเปิด LED ไว้โดยไม่สั่งปิดก่อน
    _ledOn = true;
    _detecting = false; // จบรอบการหน่วง รอเริ่มนับรอบใหม่เมื่อสัญญาณขาดช่วง
    // }
  }
  else
  {
    // หากสัญญาณขาดช่วง ให้รีเซ็ตสถานะการหน่วงก่อนเปิดไฟ
    _detecting = false;
  }

  // หากไฟเปิดอยู่และเวลาผ่านไปครบ _holdMs นับจากจุดที่เริ่มนับเวลาเปิดล่าสุด ให้ปิดไฟ
  if (_ledOn && (now - _lastDetectTime >= _holdMs))
  {
    digitalWrite(_pinLed, LOW);
    _ledOn = false;
  }
}