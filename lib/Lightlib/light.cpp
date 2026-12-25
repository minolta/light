#include "Light.h"

Light::Light(uint8_t pinPir, uint8_t pinLed, int lightThreshold,
             unsigned long holdMs, uint8_t pinLight,
             unsigned long detectDelayMs, bool autoOpen,
             int autoOpenThreshold, uint8_t pinStatus)
{
  _pinPir = pinPir;
  _pinLed = pinLed;
  _threshold = lightThreshold;
  _holdMs = holdMs;
  _pinLight = pinLight;
  _detectDelayMs = detectDelayMs;
  _autoOpen = autoOpen;
  _pinStatus = pinStatus;
  // หากไม่ระบุ autoOpenThreshold (ค่าเป็น -1) ให้เริ่มต้นเท่ากับ lightThreshold แต่แยกตัวแปรอิสระหลังสร้าง
  _autoOpenThreshold = (autoOpenThreshold >= 0) ? autoOpenThreshold : lightThreshold;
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

void Light::setStatusPin(uint8_t pinStatus)
{
  if (_pinStatus != NO_PIN && _pinStatus != pinStatus)
  {
    digitalWrite(_pinStatus, LOW);
  }
  _pinStatus = pinStatus;
  if (_pinStatus != NO_PIN)
  {
    pinMode(_pinStatus, OUTPUT);
    digitalWrite(_pinStatus, _statusOn ? HIGH : LOW);
  }
  else
  {
    _statusOn = false;
  }
}

uint8_t Light::getStatusPin() const
{
  return _pinStatus;
}

void Light::begin()
{
  pinMode(_pinPir, INPUT);
  pinMode(_pinLed, OUTPUT);
  digitalWrite(_pinLed, LOW);

  if (_pinStatus != NO_PIN)
  {
    pinMode(_pinStatus, OUTPUT);
    digitalWrite(_pinStatus, LOW);
  }

  _detecting = false;
  _ledOn = false;
  _statusOn = false;
}

int Light::readLightLevel()
{
  return analogRead(_pinLight);
}

bool Light::isPersonDetected()
{
  return digitalRead(_pinPir) == HIGH;
}

void Light::setAutoOpen(bool enabled)
{
  _autoOpen = enabled;
}

bool Light::isAutoOpen() const
{
  return _autoOpen;
}

void Light::setAutoOpenThreshold(int threshold)
{
  _autoOpenThreshold = threshold;
}

int Light::getAutoOpenThreshold() const
{
  return _autoOpenThreshold;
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

// อัปเดตสถานะเซ็นเซอร์ ตัวจับเวลา สถานะไฟ และพินสถานะในแต่ละรอบของ loop()
void Light::update()
{
  bool person = isPersonDetected(); // ตรวจจับการเคลื่อนไหว
  unsigned long now = millis();     // เวลาปัจจุบัน (ms)

  // อัปเดตพินสถานะทันทีเมื่อตรวจจับคนได้ (ไม่รอเกณฑ์แสงหรือโหมดเปิดไฟหลัก)
  if (_pinStatus != NO_PIN)
  {
    if (person != _statusOn)
    {
      digitalWrite(_pinStatus, person ? HIGH : LOW);
      _statusOn = person;
    }
  }

  // อ่านค่าพินอะนาล็อกเฉพาะเมื่อครบระยะเว้น (ทุก 100 ms) เพื่อลดการเรียก analogRead ถี่เกินไป
  if (_lastLightRead == 0 || (now - _lastLightRead >= 100))
  {
    _cachedLightLv = readLightLevel();
    _lastLightRead = now;
  }

  bool pirLowLight = (_cachedLightLv <= _threshold);
  bool autoLowLight = (_cachedLightLv <= _autoOpenThreshold);

  bool autoOpenTrigger = _autoOpen && autoLowLight;
  bool pirTrigger = person && pirLowLight;

  if (autoOpenTrigger || pirTrigger)
  {
    _lastDetectTime = now;       // อัปเดตเวลาล่าสุดเพื่อคงสถานะเปิดไฟไว้
    digitalWrite(_pinLed, HIGH); // เปิดหรือคงสถานะเปิด LED ไว้
    _ledOn = true;
    _detecting = pirTrigger;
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