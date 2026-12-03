#ifndef LDR_SENSOR_H
#define LDR_SENSOR_H

#include <Arduino.h>

class LdrSensor {
public:
  LdrSensor(int pin, bool nightIsHigh, int lowThreshold, int highThreshold, unsigned long debounceMs);

  void begin();
  bool update(unsigned long now);
  bool isNight() const;
  int readRaw() const;

private:
  int _pin;
  bool _nightIsHigh;
  int _lowThreshold;
  int _highThreshold;
  unsigned long _debounceMs;

  bool _isNight;
  bool _pendingNight;
  unsigned long _lastChangeTime;

  bool evaluateRawNight(int raw) const;
};

#endif
