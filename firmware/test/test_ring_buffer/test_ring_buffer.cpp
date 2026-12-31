// Copyright 2026 Daniel Dausend
// SPDX-License-Identifier: Apache-2.0

#include <unity.h>
#include "ring_buffer.h"

void setUp(void) {
    // Executed before each test
}

void tearDown(void) {
    // Executed after each test
}

void test_initial_state(void) {
    // Arrange
    constexpr std::size_t capacity = 5;

    // Act
    RingBuffer<int, capacity> buffer{};

    // Assert
    TEST_ASSERT_EQUAL_size_t(0, buffer.size());
    TEST_ASSERT_TRUE(buffer.empty());
    TEST_ASSERT_FALSE(buffer.full());
}

void test_push_single_element(void) {
    // Arrange
    RingBuffer<const char*, 3> buffer{};

    // Act
    buffer.push("Hello World");

    // Assert
    TEST_ASSERT_EQUAL_size_t(1, buffer.size());
    TEST_ASSERT_EQUAL_STRING("Hello World", buffer.at(0));
    TEST_ASSERT_FALSE(buffer.empty());
    TEST_ASSERT_FALSE(buffer.full());
}

void test_push_multiple_elements(void) {
    // Arrange
    RingBuffer<const char*, 3> buffer{};

    // Act
    buffer.push("Hello");
    buffer.push("World");

    // Assert
    TEST_ASSERT_EQUAL_size_t(2, buffer.size());
    TEST_ASSERT_EQUAL_STRING("Hello", buffer.at(0));
    TEST_ASSERT_EQUAL_STRING("World", buffer.at(1));
    TEST_ASSERT_FALSE(buffer.empty());
    TEST_ASSERT_FALSE(buffer.full());
}

void test_reaching_capacity(void) {
    // Arrange
    RingBuffer<const char*, 3> buffer{};
    buffer.push("Hello");
    buffer.push("World");

    // Act
    buffer.push("1337");

    // Assert
    TEST_ASSERT_EQUAL_size_t(3, buffer.size());
    TEST_ASSERT_EQUAL_STRING("Hello", buffer.at(0));
    TEST_ASSERT_EQUAL_STRING("World", buffer.at(1));
    TEST_ASSERT_EQUAL_STRING("1337", buffer.at(2));
    TEST_ASSERT_FALSE(buffer.empty());
    TEST_ASSERT_TRUE(buffer.full());
}

void test_overwrite_oldest_element(void) {
    // Arrange
    RingBuffer<const char*, 3> buffer{};
    buffer.push("Hello");
    buffer.push("World");
    buffer.push("1337");

    // Act
    buffer.push("overwrite");

    // Assert
    TEST_ASSERT_EQUAL_size_t(3, buffer.size());
    TEST_ASSERT_EQUAL_STRING("World", buffer.at(0));
    TEST_ASSERT_EQUAL_STRING("1337", buffer.at(1));
    TEST_ASSERT_EQUAL_STRING("overwrite", buffer.at(2));
    TEST_ASSERT_FALSE(buffer.empty());
    TEST_ASSERT_TRUE(buffer.full());
}

void test_multiple_wrap_arounds(void) {
    // Arrange
    RingBuffer<const char*, 3> buffer{};

    // Act
    buffer.push("alpha");
    buffer.push("beta");
    buffer.push("gamma");
    buffer.push("delta");
    buffer.push("epsilon");
    buffer.push("zeta");
    buffer.push("eta");

    // Assert
    TEST_ASSERT_EQUAL_size_t(3, buffer.size());
    TEST_ASSERT_EQUAL_STRING("epsilon", buffer.at(0));
    TEST_ASSERT_EQUAL_STRING("zeta", buffer.at(1));
    TEST_ASSERT_EQUAL_STRING("eta", buffer.at(2));
    TEST_ASSERT_FALSE(buffer.empty());
    TEST_ASSERT_TRUE(buffer.full());
}

void test_clear(void) {
    // Arrange
    RingBuffer<const char*, 3> buffer{};
    buffer.push("alpha");
    buffer.push("beta");
    buffer.push("gamma");
    buffer.push("delta");

    // Act
    buffer.clear();

    // Assert
    TEST_ASSERT_EQUAL_size_t(0, buffer.size());
    TEST_ASSERT_TRUE(buffer.empty());
    TEST_ASSERT_FALSE(buffer.full());
}

void test_reuse_after_clear(void) {
    // Arrange
    RingBuffer<const char*, 3> buffer{};
    buffer.push("alpha");
    buffer.push("beta");
    buffer.clear();

    // Act
    buffer.push("gamma");
    buffer.push("delta");

    // Assert
    TEST_ASSERT_EQUAL_size_t(2, buffer.size());
    TEST_ASSERT_EQUAL_STRING("gamma", buffer.at(0));
    TEST_ASSERT_EQUAL_STRING("delta", buffer.at(1));
    TEST_ASSERT_FALSE(buffer.empty());
    TEST_ASSERT_FALSE(buffer.full());
}

void test_capacity_one(void) {
    // Arrange
    RingBuffer<const char*, 1> buffer{};

    // Act
    buffer.push("alpha");

    // Assert
    TEST_ASSERT_EQUAL_size_t(1, buffer.size());
    TEST_ASSERT_EQUAL_STRING("alpha", buffer.at(0));
    TEST_ASSERT_FALSE(buffer.empty());
    TEST_ASSERT_TRUE(buffer.full());
}

void test_capacity_one_overwrite(void) {
    // Arrange
    RingBuffer<const char*, 1> buffer{};
    buffer.push("alpha");

    // Act
    buffer.push("beta");

    // Assert
    TEST_ASSERT_EQUAL_size_t(1, buffer.size());
    TEST_ASSERT_EQUAL_STRING("beta", buffer.at(0));
    TEST_ASSERT_FALSE(buffer.empty());
    TEST_ASSERT_TRUE(buffer.full());
}

void test_push_copies_struct(void) {
    // Arrange
    struct TestEntry {
        char message[6];
    };

    RingBuffer<TestEntry, 3> buffer{};
    TestEntry entry{"Hello"};

    // Act
    buffer.push(entry);
    entry.message[0] = 'Y';

    //Assert
    TEST_ASSERT_EQUAL_STRING("Hello", buffer.at(0).message);    
}

int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_initial_state);
    RUN_TEST(test_push_single_element);
    RUN_TEST(test_push_multiple_elements);
    RUN_TEST(test_reaching_capacity);
    RUN_TEST(test_overwrite_oldest_element);
    RUN_TEST(test_multiple_wrap_arounds);
    RUN_TEST(test_clear);
    RUN_TEST(test_reuse_after_clear);
    RUN_TEST(test_capacity_one);
    RUN_TEST(test_capacity_one_overwrite);
    RUN_TEST(test_push_copies_struct);

    return UNITY_END();
}