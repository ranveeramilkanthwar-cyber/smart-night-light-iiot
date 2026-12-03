#ifndef PIR_SENSOR_H
#define PIR_SENSOR_H

#include <Arduino.h>

class PirSensor {
public:
  PirSensor(int pin,
            unsigned long warmupMs,
            unsigned long confirmMs,
            unsigned long onDurationMs,
            unsigned long stuckWarnMs);

  void begin();
  void update(unsigned long now, bool allowTrigger);

  bool isArmed() const;
  bool isMotionLedOn() const;
  int readRaw() const;

private:
  int _pin;
  unsigned long _warmupMs;
  unsigned long _confirmMs;
  unsigned long _onDurationMs;
  unsigned long _stuckWarnMs;

  unsigned long _bootTime;
  bool _armed;
  bool _motionLedOn;
  bool _lockoutUntilLow;
  unsigned long _motionStartTime;

  bool _highPending;
  unsigned long _highSince;

  unsigned long _continuousHighStart;
  bool _stuckWarned;
};

#endif
