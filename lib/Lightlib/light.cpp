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

void Light::update()
{
  bool person = isPersonDetected();
  int lightLv = readLightLevel();
  unsigned long now = millis();

  bool triggerCondition = person && (lightLv < _threshold);

  if (triggerCondition)
  {
    _lastDetectTime = now; // อัปเดตเวลาล่าสุดที่เจอคนในที่แสงน้อย

    if (!_detecting)
    {
      _detectStartTime = now;
      _detecting = true;
    }

    // ครบเวลาที่กำหนดให้คนอยู่ใกล้ก่อนเปิดไฟหรือยัง
    if (now - _detectStartTime >= _detectDelayMs)
    {
      if (!_ledOn)
      {
        digitalWrite(_pinLed, HIGH);
        _ledOn = true;
      }
    }
  }
  else
  {
    // หากสัญญาณขาดช่วงก่อนเปิดไฟ ให้เริ่มนับเวลาหน่วงใหม่ตั้งแต่ต้น
    _detecting = false;
  }

  // ตรวจสอบว่าหมดเวลาค้างหลังเปิดไฟหรือยัง
  if (_ledOn && (now - _lastDetectTime >= _holdMs))
  {
    digitalWrite(_pinLed, LOW);
    _ledOn = false;
  }
}