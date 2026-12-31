// Copyright 2026 Daniel Dausend
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <stdint.h>

namespace diagnostics {

    /**
    * @brief Initializes the serial interface for diagnostic output.
    *
    * @param baudRate Serial communication speed in bits per second.
    *                 Defaults to 115200.
    * @param timeoutMs Maximum waiting time for a serial connection
    *                  in milliseconds. 
    *                  Defaults to 3000.
    *
    * @note The timeout ensures that execution continues without a connected host.
    */
    void init(uint32_t baudRate = 115200, uint32_t timeoutMs = 3000);

    /**
     * @brief Prints an informational message to the serial interface,
     *        e.g. task succeeded.
     * 
     * @param message String containing the message.
     * 
     * @pre The serial interface must be initialized!
     */
    void info(const char* message);

    /**
     * @brief Reports a fatal error and blocks further execution 
     *        of the calling task.
     * 
     * Repeats the error message every 1000 milliseconds.
     * This function never returns.
     * 
     * @param message String containing the message.
     * 
     * @pre The serial interface must be initialized!
     * @warning Active hardware peripherals may continue operating.
     */
    [[noreturn]] void fatalError(const char* message);

    /**
     * @brief Prints all buffered log entries to the serial interface
     *        in chronological order, starting with the oldest entry.
     * 
     * @pre The diagnostics module must be initialized.
     * @note The buffer remains unchanged after this operation.
     * @note Time complexity is O(n), where n is the number of entries.
     */
    void dump();

    /**
     * @brief Processes incomig diagnostics commands from the
     *        serial interface
     * 
     * @pre The diagnostics module must be initialized.
     * @note Call periodically from the main loop.
     * @see dump()
     */
    void update();
}