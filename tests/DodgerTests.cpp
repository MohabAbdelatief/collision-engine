#include <gtest/gtest.h>
#include "DodgerGame.hpp"

TEST(getDifficulty, IsMediumAtThirtySeconds) {
    Difficulty difficulty = getDifficulty(30.0f);
    EXPECT_EQ(difficulty.name, "Medium");
}

TEST(getDifficulty, IsEasyJustBeforeThirtySeconds) {
    Difficulty difficulty = getDifficulty(29.9f);
    EXPECT_EQ(difficulty.name, "Easy");
}

TEST(getDifficulty, IsMediumJustBeforeNinetySeconds) {
    Difficulty difficulty = getDifficulty(89.9f);
    EXPECT_EQ(difficulty.name, "Medium");
}

TEST(getDifficulty, IsHardAtNinetySeconds) {
    Difficulty difficulty = getDifficulty(90.0f);
    EXPECT_EQ(difficulty.name, "Hard");
}

TEST(getDifficulty, IsHardJustBeforeThreeMinutes) {
    Difficulty difficulty = getDifficulty(179.9f);
    EXPECT_EQ(difficulty.name, "Hard");
}

TEST(getDifficulty, IsExtremeAtThreeMinutes) {
    Difficulty difficulty = getDifficulty(180.0f);
    EXPECT_EQ(difficulty.name, "Extreme");
}

TEST(getDifficulty, IsEasyForNegativeTime) {
    Difficulty difficulty = getDifficulty(-180.0f);
    EXPECT_EQ(difficulty.name, "Easy");
}
