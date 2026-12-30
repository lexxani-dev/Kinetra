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
    void push(const T& value) {
        this->buffer[writeIndex] = value;
        writeIndex = (writeIndex + 1) % Capacity;
        if(!full()) {
            count++;
        }
    }

    const T& at(std::size_t index) const {
        assert(index < count);

        if (full()) {
            const std::size_t searchedIndex = (writeIndex + index) % Capacity;
            return this->buffer[searchedIndex];
        }

        return this->buffer[index];
    }

    std::size_t size() const {
        return count;
    }

    bool empty() const {
        return count == 0;
    }

    bool full() const {
        return count == Capacity;
    }

    void clear() {
        writeIndex = 0; 
        count = 0;
    }

private:
    T buffer[Capacity]{};
    std::size_t writeIndex = 0;
    std::size_t count = 0;
};