// Copyright 2026 Daniel Dausend
// SPDX-License-Identifier: Apache-2.0

#include <Arduino.h>
#include "diagnostics.h"

constexpr uint8_t PWM_PIN = 4;              // PWM-Pin at ESP32-C3-Zero
constexpr uint32_t PWM_FREQUENCY = 16000;   // PWM-Frequency in Hz
constexpr uint8_t PWM_RESOLUTION = 10;      // 10 bit resolution 

void setup() {
  diagnostics::init();

  if(!ledcAttach(PWM_PIN, PWM_FREQUENCY, PWM_RESOLUTION)) {
    diagnostics::fatalError("Failed to attach PWM pin.");
  }

  diagnostics::info("PWM pin attached successfully.");
  
  const uint32_t dutyCycle = (1U << PWM_RESOLUTION) / 2;

  if(!ledcWrite(PWM_PIN, dutyCycle)) {
    diagnostics::fatalError("Failed to set PWM duty cycle.");
  }

  diagnostics::info("PWM initialized successfully.");
}

void loop() {
  diagnostics::info("ESP32 is running.");
  delay(1000);
}