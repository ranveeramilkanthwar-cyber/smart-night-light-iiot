#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// =========================================================================
// HARDWARE PIN MAPPING (ARDUINO UNO - ZERO EXTERNAL RESISTORS)
// =========================================================================
//   1. 3-Leg LDR Module : VCC -> 5V | GND -> GND | Signal (DO/AO) -> A0
//   2. HC-SR501 PIR     : VCC -> 5V | GND -> GND | OUT (Middle)   -> D2
//   3. LED 1 (Day/Night): Long Leg (+) -> ~9 (D9)  | Short Leg (-) -> GND
//   4. LED 2 (5s Motion): Long Leg (+) -> ~10 (D10)| Short Leg (-) -> GND
// =========================================================================
const int PIN_LDR        = A0;
const int PIN_PIR        = 2;
const int PIN_LED_NIGHT  = 9;
const int PIN_LED_MOTION = 10;

// =========================================================================
// 3V LED SAFETY CAP (CRITICAL: NO PHYSICAL RESISTORS USED)
// =========================================================================
// Limits average output on D9/D10 to ~2.95V so bare 3V LEDs never burn out.
// NEVER exceed 160 or wire LEDs directly to 5V.
const int SAFE_3V_PWM = 155;

// =========================================================================
// LDR DAY / NIGHT CALIBRATION
// =========================================================================
// true  = module outputs HIGH (>600) in dark and LOW (<400) in bright light
// false = module outputs LOW (<400) in dark and HIGH (>600) in bright light
const bool NIGHT_IS_HIGH = true;
const int LDR_HIGH_THRESHOLD = 600;
const int LDR_LOW_THRESHOLD  = 400;
const unsigned long LDR_DEBOUNCE_MS = 300;

// =========================================================================
// PIR MOTION SENSOR CONFIGURATION ("LESS RANGE" + RELIABLE 5s TRIGGER)
// =========================================================================
// Note on HC-SR501 Range:
//   Physical detection range (~3m min to ~7m max) is set by the orange
//   Sx (Sensitivity) dial on the PIR PCB: turn Sx COUNTER-CLOCKWISE (left)
//   for the shortest/less range, and Tx (Time Delay) fully COUNTER-CLOCKWISE
//   (left) for the fastest ~3s hardware reset.
const unsigned long PIR_WARMUP_MS       = 5000;  // 5s stabilization on boot
const unsigned long PIR_CONFIRM_MS      = 50;    // 50ms HIGH confirm filter
const unsigned long MOTION_ON_MS        = 5000;  // LED 2 stays ON strictly 5s
const unsigned long PIR_STUCK_WARN_MS   = 15000; // Warn if D2 stays HIGH >15s

// false = LED 2 (D10) triggers on motion during BOTH day and night
// true  = LED 2 (D10) triggers on motion ONLY at night
const bool NIGHT_ONLY_MOTION = false;

#endif
