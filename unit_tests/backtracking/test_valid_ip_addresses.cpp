#include "backtracking/valid_ip_addresses.hpp"
#include <gtest/gtest.h>

TEST(ValidIPAddressesTest, BasicCase) {
    std::string input = "19216811";
    // Possible: 19.216.81.1, 192.16.8.11, etc.
    std::vector<std::string> actual = validIPAddresses(input);

    // Check if a known valid combination exists in the result
    EXPECT_TRUE(std::find(actual.begin(), actual.end(), "192.168.1.1") != actual.end());
    EXPECT_FALSE(actual.empty());
}

TEST(ValidIPAddressesTest, MinimumLength) {
    std::string input = "1111";
    std::vector<std::string> expected = {"1.1.1.1"};
    std::vector<std::string> actual = validIPAddresses(input);
    EXPECT_EQ(actual, expected);
}

TEST(ValidIPAddressesTest, LeadingZeros) {
    // Should not allow "01", but "0" is fine.
    std::string input = "100100";
    std::vector<std::string> actual = validIPAddresses(input);

    // "10.0.10.0" is valid, but "1.00.1.0" or "10.0.1.00" are not.
    for (const std::string& ip : actual) {
        // Simple check: no segment should start with '0' unless it is just "0"
        // This is implicitly handled by your backtrack logic, confirming here.
        EXPECT_TRUE(ip.find(".00") == std::string::npos);
    }
    EXPECT_TRUE(std::find(actual.begin(), actual.end(), "10.0.10.0") != actual.end());
}

TEST(ValidIPAddressesTest, MaxValueConstraint) {
    // 255255255255 is valid, but 256... is not.
    std::string input = "255255255255";
    std::vector<std::string> expected = {"255.255.255.255"};
    std::vector<std::string> actual = validIPAddresses(input);
    EXPECT_EQ(actual, expected);

    std::string invalidInput = "256256256256";
    std::vector<std::string> actualInvalid = validIPAddresses(invalidInput);
    EXPECT_TRUE(actualInvalid.empty());
}

TEST(ValidIPAddressesTest, StringTooShortOrLong) {
    // Less than 4 chars
    EXPECT_TRUE(validIPAddresses("123").empty());

    // More than 12 chars
    EXPECT_TRUE(validIPAddresses("1234567890123").empty());
}

TEST(ValidIPAddressesTest, MultipleValidPermutations) {
    std::string input = "25525511135";
    std::vector<std::string> actual = validIPAddresses(input);

    // Should find both due to the 111 vs 11.1 split
    EXPECT_TRUE(std::find(actual.begin(), actual.end(), "255.255.11.135") != actual.end());
    EXPECT_TRUE(std::find(actual.begin(), actual.end(), "255.255.111.35") != actual.end());
    EXPECT_EQ(actual.size(), 2);
}