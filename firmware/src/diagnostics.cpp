// Copyright 2026 Daniel Dausend
// SPDX-License-Identifier: Apache-2.0

#include "diagnostics.h"
#include "ring_buffer.h"
#include <Arduino.h>
#include <cstdio>
#include <cinttypes>

namespace diagnostics {

    namespace {

        // Supported log levels 
        enum class LogLevel : uint8_t {
            DEBUG,
            INFO,
            WARNING,
            ERROR
        };

        // Buffered log entry
        struct LogEntry {
            uint32_t timestampMs;       // Milliseconds since system startup
            LogLevel level;
            char message[128];          // 128 bytes including null terminator
        };

        // Circular buffer for recent log entries
        RingBuffer<LogEntry, 16> logBuffer{};

        // Convert LogLevel into string
        const char* toString(LogLevel level) {
            switch (level) {
                case LogLevel::INFO:    return "INFO";
                case LogLevel::DEBUG:   return "DEBUG";
                case LogLevel::ERROR:   return "ERROR";
                case LogLevel::WARNING: return "WARNING";
            }
            return "UNKNOWN";
        }

        void printEntry(const LogEntry& entry) {
            Serial.printf("[%" PRIu32 " ms] [%s] %s\n", entry.timestampMs, toString(entry.level), entry.message);
        }
        
    }
    
    void init(uint32_t baudRate) {
        Serial.begin(baudRate);
    }

    void info(const char* message) {
        LogEntry entry{};
        entry.timestampMs = millis();

        std::snprintf(entry.message, sizeof(entry.message), "%s", message);
        entry.level = LogLevel::INFO;

        logBuffer.push(entry);
        printEntry(entry);
    }

    void error(const char* message) {
        LogEntry entry{};
        entry.timestampMs = millis();
        entry.level = LogLevel::ERROR;

        std::snprintf(entry.message, sizeof(entry.message), "%s", message);

        logBuffer.push(entry);
        printEntry(entry);
    }

    void fatalError(const char* message) {
        LogEntry entry{};
        entry.timestampMs = millis();

        std::snprintf(entry.message, sizeof(entry.message), "%s", message);
        entry.level = LogLevel::ERROR;

        logBuffer.push(entry);

        while(true) {
            printEntry(entry);
            delay(1000);
        }
    }

    void dump() {
        for (size_t i = 0; i < logBuffer.size(); i++)
        {
            printEntry(logBuffer.at(i));
        }
    }

    void update() {
        const int byte = Serial.read();

        if (byte == -1) {
            return;
        }

        switch (byte)
        {
        case 'L':                               // Print logBuffer
            diagnostics::dump();
            break;

        case 'C':                               // Clear logBuffer
            diagnostics::logBuffer.clear();
            break;
        /*
        case 'H':                               // Show commands
            diagnostics::showCommands();
            break;
        */
        
        default:
            break;
        }
    }
}