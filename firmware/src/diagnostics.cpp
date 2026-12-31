// Copyright 2026 Daniel Dausend
// SPDX-License-Identifier: Apache-2.0

#include "diagnostics.h"
#include <Arduino.h>

namespace diagnostics {

    void init(uint32_t baudRate, uint32_t timeoutMs) {
        Serial.begin(baudRate);

        const uint32_t start = millis();

        while (!Serial && millis() - start < timeoutMs)
        {
            delay(10);
        }

        delay(3000); // Temporary debugging delay
    }

    void info(const char* message) {
        Serial.print("[INFO] ");
        Serial.println(message);
    }

    void fatalError(const char* message) {
        while(true) {
            Serial.print("[ERROR] ");
            Serial.println(message);
            delay(1000);
        }
    }
}