#include "pir_sensor.h"

PirSensor::PirSensor(int pin,
                     unsigned long warmupMs,
                     unsigned long confirmMs,
                     unsigned long onDurationMs,
                     unsigned long stuckWarnMs)
  : _pin(pin),
    _warmupMs(warmupMs),
    _confirmMs(confirmMs),
    _onDurationMs(onDurationMs),
    _stuckWarnMs(stuckWarnMs),
    _bootTime(0),
    _armed(false),
    _motionLedOn(false),
    _lockoutUntilLow(false),
    _motionStartTime(0),
    _highPending(false),
    _highSince(0),
    _continuousHighStart(0),
    _stuckWarned(false) {}

void PirSensor::begin() {
  pinMode(_pin, INPUT);
  _bootTime = millis();
  _armed = false;
  _motionLedOn = false;
  _lockoutUntilLow = false;
  _highPending = false;
  _continuousHighStart = 0;
  _stuckWarned = false;
}

void PirSensor::update(unsigned long now, bool allowTrigger) {
  int raw = digitalRead(_pin);

  // Track continuous HIGH duration to diagnose stuck Tx dial or loose wiring
  if (raw == HIGH) {
    if (_continuousHighStart == 0) {
      _continuousHighStart = now;
    } else if (!_stuckWarned && (now - _continuousHighStart >= _stuckWarnMs)) {
      _stuckWarned = true;
      Serial.println("[WARN] PIR D2 stayed HIGH >15s. Turn Tx & Sx dials counter-clockwise (left) for less range & faster reset.");
    }
  } else {
    _continuousHighStart = 0;
    _stuckWarned = false;
  }

  // Wait for PIR sensor startup stabilization
  if (!_armed) {
    if (now - _bootTime >= _warmupMs) {
      _armed = true;
      Serial.print("[READY] PIR armed | D2=");
      Serial.println(raw);
    }
    return;
  }

  // Clear re-trigger lockout as soon as PIR drops back to LOW
  if (raw == LOW) {
    if (_lockoutUntilLow) {
      _lockoutUntilLow = false;
      Serial.println("[PIR] Reset to LOW (ready for next motion)");
    }
    _highPending = false;
  } else {
    if (!_highPending) {
      _highPending = true;
      _highSince = now;
    }
  }

  // Trigger LED 2 for strict 5s burst once HIGH is confirmed
  bool highConfirmed = _highPending && (now - _highSince >= _confirmMs);
  if (!_motionLedOn && !_lockoutUntilLow && allowTrigger && highConfirmed) {
    _motionLedOn = true;
    _lockoutUntilLow = true;
    _motionStartTime = now;
    Serial.println("[MOTION] Triggered! LED 2 ON for 5s");
  }

  // Strict 5-second shutoff even if motion continues
  if (_motionLedOn && (now - _motionStartTime >= _onDurationMs)) {
    _motionLedOn = false;
    Serial.println("[MOTION] 5s complete -> LED 2 OFF");
  }
}

bool PirSensor::isArmed() const {
  return _armed;
}

bool PirSensor::isMotionLedOn() const {
  return _motionLedOn;
}

int PirSensor::readRaw() const {
  return digitalRead(_pin);
}
