#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H

#include <Arduino.h>

class LedController {
public:
  LedController(int nightPin, int motionPin, int maxSafePwm);

  void begin();
  void runStartupSelfTest(unsigned long durationMs = 1000);
  void setNightLed(bool on);
  void setMotionLed(bool on);

private:
  int _nightPin;
  int _motionPin;
  int _maxSafePwm;

  void writeSafePwm(int pin, int pwm);
};

#endif
