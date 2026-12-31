// Copyright 2026 Daniel Dausend
// SPDX-License-Identifier: Apache-2.0

#pragma once

#pragma once

#include <cstddef>
#include <cassert>

/**
 * @brief Generic fixed-capacity ring buffer with automatic overwriting
 *        of the oldest element when full.
 *
 * Provides constant-time insertion and random access in chronological
 * order. All elements are stored in a fixed-size internal array.
 *
 * @tparam T        Type of the stored elements.
 * @tparam Capacity Maximum number of elements. Must be greater than zero.
 *
 * @note Index 0 refers to the oldest stored element.
 */
template <typename T, std::size_t Capacity>
class RingBuffer {
    static_assert(Capacity > 0, "Capacity must be greater than zero");

public:

    /**
     * @brief Stores a copy of the given element in the ring buffer.
     *        Overwrites the oldest element, if the buffer is full.
     * 
     * @param value Value element of type T to be stored.
     * 
     * @note Time complexity is O(1), excluding the copy assignment of T.
     */
    void push(const T& value) {
        this->buffer[writeIndex] = value;
        writeIndex = (writeIndex + 1) % Capacity;
        if(!full()) {
            count++;
        }
    }

    /**
     * @brief Returns a const reference to the element at the given
     *        logical index in chronological order.
     *
     * @param index Zero-based logical index, starting at the oldest element.
     * @return Const reference to the requested element.
     *
     * @pre index < size().
     * @note Time complexity is O(1).
     */
    const T& at(std::size_t index) const {
        assert(index < count);

        if (full()) {
            const std::size_t searchedIndex = (writeIndex + index) % Capacity;
            return this->buffer[searchedIndex];
        }

        return this->buffer[index];
    }

    /**
     * @brief Returns the number of elements currently stored in the buffer.
     *
     * @return Number of stored elements.
     */
    std::size_t size() const {
        return count;
    }

    /**
     * @brief Checks whether the buffer is empty.
     *
     * @return True if the buffer contains no elements, false otherwise.
     */
    bool empty() const {
        return count == 0;
    }
    
    /**
     * @brief Checks whether the buffer has reached its capacity.
     *
     * @return True if the buffer is full, false otherwise.
     */
    bool full() const {
        return count == Capacity;
    }

    /**
     * @brief Resets the buffer to its initial logical state.
     *
     * @note Previously stored elements remain in memory until overwritten.
     * @note Time complexity is O(1).
    */
    void clear() {
        writeIndex = 0; 
        count = 0;
    }

private:
    T buffer[Capacity]{};
    std::size_t writeIndex = 0;
    std::size_t count = 0;
};