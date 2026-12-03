#include "ldr_sensor.h"

LdrSensor::LdrSensor(int pin, bool nightIsHigh, int lowThreshold, int highThreshold, unsigned long debounceMs)
  : _pin(pin),
    _nightIsHigh(nightIsHigh),
    _lowThreshold(lowThreshold),
    _highThreshold(highThreshold),
    _debounceMs(debounceMs),
    _isNight(false),
    _pendingNight(false),
    _lastChangeTime(0) {}

void LdrSensor::begin() {
  pinMode(_pin, INPUT);
  int raw = analogRead(_pin);
  int midpoint = (_lowThreshold + _highThreshold) / 2;
  _isNight = _nightIsHigh ? (raw > midpoint) : (raw < midpoint);
  _pendingNight = _isNight;
  _lastChangeTime = millis();
}

bool LdrSensor::evaluateRawNight(int raw) const {
  if (_nightIsHigh) {
    return _isNight ? (raw > _lowThreshold) : (raw > _highThreshold);
  }
  return _isNight ? (raw < _highThreshold) : (raw < _lowThreshold);
}

bool LdrSensor::update(unsigned long now) {
  int raw = analogRead(_pin);
  bool rawNight = evaluateRawNight(raw);

  if (rawNight != _pendingNight) {
    _pendingNight = rawNight;
    _lastChangeTime = now;
    return false;
  }

  if (_pendingNight != _isNight && (now - _lastChangeTime >= _debounceMs)) {
    _isNight = _pendingNight;
    return true;
  }

  return false;
}

bool LdrSensor::isNight() const {
  return _isNight;
}

int LdrSensor::readRaw() const {
  return analogRead(_pin);
}
