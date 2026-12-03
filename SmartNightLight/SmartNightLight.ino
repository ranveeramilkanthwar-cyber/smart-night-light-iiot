// =========================================================================
// SMART NIGHT LIGHT - MODULAR DUAL-LED CONTROLLER (ARDUINO UNO)
// =========================================================================
// Modules:
//   - config.h         : Pins, 3V PWM safety cap, LDR & PIR settings
//   - led_controller.* : Safe 3V PWM driver for LED 1 (D9) & LED 2 (D10)
//   - ldr_sensor.*     : 3-leg LDR Day/Night detector with anti-blink filter
//   - pir_sensor.*     : HC-SR501 motion detector (strict 5s burst)
// =========================================================================

#include "config.h"
#include "led_controller.h"
#include "ldr_sensor.h"
#include "pir_sensor.h"

LedController leds(PIN_LED_NIGHT, PIN_LED_MOTION, SAFE_3V_PWM);
LdrSensor ldr(PIN_LDR, NIGHT_IS_HIGH, LDR_LOW_THRESHOLD, LDR_HIGH_THRESHOLD, LDR_DEBOUNCE_MS);
PirSensor pir(PIN_PIR, PIR_WARMUP_MS, PIR_CONFIRM_MS, MOTION_ON_MS, PIR_STUCK_WARN_MS);

void setup() {
  Serial.begin(9600);
  Serial.println("==========================================");
  Serial.println("SMART NIGHT LIGHT (MODULAR SAFE 3V BUILD)");
  Serial.println("==========================================");

  leds.begin();
  leds.runStartupSelfTest(1000);

  ldr.begin();
  pir.begin();

  Serial.print("[INIT] LDR A0=");
  Serial.print(ldr.readRaw());
  Serial.print(" -> ");
  Serial.println(ldr.isNight() ? "NIGHT (LED 1 ON)" : "DAY (LED 1 OFF)");
  Serial.println("[INIT] Warming up PIR sensor for 5s (LED 1 active)...");
}

void loop() {
  unsigned long now = millis();

  // 1. Update Day/Night state & drive LED 1 (D9)
  if (ldr.update(now)) {
    Serial.print("[LDR] Switched to ");
    Serial.print(ldr.isNight() ? "NIGHT (LED 1 ON)" : "DAY (LED 1 OFF)");
    Serial.print(" | A0=");
    Serial.println(ldr.readRaw());
  }
  leds.setNightLed(ldr.isNight());

  // 2. Update PIR Motion state & drive LED 2 (D10)
  bool motionAllowed = (!NIGHT_ONLY_MOTION || ldr.isNight());
  pir.update(now, motionAllowed);
  leds.setMotionLed(pir.isMotionLedOn());

  delay(20);
}
