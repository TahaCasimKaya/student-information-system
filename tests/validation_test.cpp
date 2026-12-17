
#include <gtest/gtest.h>
#include "validation.hpp"

// Test an empty string.
TEST(ValidationTest, EmptyString) {
    EXPECT_TRUE(isEmpty(""));
}

// Test a string containing only spaces.
TEST(ValidationTest, OnlySpaces) {
    EXPECT_TRUE(isEmpty("   "));
}

// Test a string containing normal text.
TEST(ValidationTest, NormalText) {
    EXPECT_FALSE(isEmpty("Taha"));
}

// Test a string containing text and spaces.
TEST(ValidationTest, TextWithSpaces) {
    EXPECT_FALSE(isEmpty("Computer Engineering"));
}

// Test a valid email address.
TEST(ValidationTest, ValidEmail) {
    EXPECT_TRUE(isValidEmail("taha@example.com"));
}

// Test an email without @.
TEST(ValidationTest, EmailWithoutAt) {
    EXPECT_FALSE(isValidEmail("tahaexample.com"));
}

// Test an email without a domain extension.
TEST(ValidationTest, EmailWithoutDot) {
    EXPECT_FALSE(isValidEmail("taha@example"));
}

// Test an email without a username.
TEST(ValidationTest, EmailWithoutUsername) {
    EXPECT_FALSE(isValidEmail("@example.com"));
}

// Test an email containing spaces.
TEST(ValidationTest, EmailWithSpaces) {
    EXPECT_FALSE(isValidEmail("taha @example.com"));
}

// Test an email ending with a dot.
TEST(ValidationTest, EmailEndingWithDot) {
    EXPECT_FALSE(isValidEmail("taha@example."));
}
