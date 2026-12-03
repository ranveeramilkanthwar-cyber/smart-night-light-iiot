#include "led_controller.h"

LedController::LedController(int nightPin, int motionPin, int maxSafePwm)
  : _nightPin(nightPin),
    _motionPin(motionPin),
    _maxSafePwm(constrain(maxSafePwm, 0, 160)) {}

void LedController::begin() {
  pinMode(_nightPin, OUTPUT);
  pinMode(_motionPin, OUTPUT);
  writeSafePwm(_nightPin, 0);
  writeSafePwm(_motionPin, 0);
}

void LedController::runStartupSelfTest(unsigned long durationMs) {
  setNightLed(true);
  setMotionLed(true);
  delay(durationMs);
  setNightLed(false);
  setMotionLed(false);
}

void LedController::setNightLed(bool on) {
  writeSafePwm(_nightPin, on ? _maxSafePwm : 0);
}

void LedController::setMotionLed(bool on) {
  writeSafePwm(_motionPin, on ? _maxSafePwm : 0);
}

void LedController::writeSafePwm(int pin, int pwm) {
  int safePwm = constrain(pwm, 0, _maxSafePwm);
  analogWrite(pin, safePwm);
}
