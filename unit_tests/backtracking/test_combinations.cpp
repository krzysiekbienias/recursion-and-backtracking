#include "backtracking/combinations.hpp"
#include <gtest/gtest.h>


TEST(Combinations, BaseCase_K3_From1To5) {
    std::vector<std::vector<int>> expected = {
        {1,2,3},
        {1,2,4},
        {1,2,5},
        {1,3,4},
        {1,3,5},
        {1,4,5},
        {2,3,4},
        {2,3,5},
        {2,4,5},
        {3,4,5}
    };

    std::vector<std::vector<int>> actual = combinations(5, 3);

    EXPECT_EQ(actual, expected);
}

TEST(Combinations, BaseCase_K2_From1To5) {
    std::vector<std::vector<int>> expected = {
        {1,2},
        {1,3},
        {1,4},
        {1,5},
        {2,3},
        {2,4},
        {2,5},
        {3,4},
        {3,5},
        {4,5}
    };

    std::vector<std::vector<int>> actual = combinations(5, 2);

    EXPECT_EQ(actual, expected);
}

TEST(Combinations, SingleElementCombinations) {
    std::vector<std::vector<int>> expected = {
        {1},
        {2},
        {3},
        {4}
    };

    std::vector<std::vector<int>> actual = combinations(4, 1);

    EXPECT_EQ(actual, expected);
}

TEST(Combinations, ChooseAllElements) {
    std::vector<std::vector<int>> expected = {
        {1,2,3,4}
    };

    std::vector<std::vector<int>> actual = combinations(4, 4);

    EXPECT_EQ(actual, expected);
}

TEST(Combinations, EmptyCombinationWhenKIsZero) {
    std::vector<std::vector<int>> expected = {
        {}
    };

    std::vector<std::vector<int>> actual = combinations(4, 0);

    EXPECT_EQ(actual, expected);
}

TEST(Combinations, NoCombinationWhenKGreaterThanN) {
    std::vector<std::vector<int>> expected = {};

    std::vector<std::vector<int>> actual = combinations(3, 5);

    EXPECT_EQ(actual, expected);
}

TEST(Combinations, SmallInput) {
    std::vector<std::vector<int>> expected = {
        {1,2}
    };

    std::vector<std::vector<int>> actual = combinations(2, 2);

    EXPECT_EQ(actual, expected);
}

TEST(Combinations, CountMatchesBinomialCoefficient) {
    std::vector<std::vector<int>> actual = combinations(6, 3);

    EXPECT_EQ(actual.size(), 20);
}

TEST(Combinations, EveryCombinationHasCorrectSize) {
    std::vector<std::vector<int>> actual = combinations(6, 4);

    for (const auto& combo : actual) {
        EXPECT_EQ(combo.size(), 4);
    }
}

TEST(Combinations, ElementsInsideEachCombinationAreStrictlyIncreasing) {
    std::vector<std::vector<int>> actual = combinations(6, 3);

    for (const auto& combo : actual) {
        for (size_t i = 1; i < combo.size(); ++i) {
            EXPECT_LT(combo[i - 1], combo[i]);
        }
    }
}