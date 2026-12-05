#include <gtest/gtest.h>

#include "Backspace.h"

TEST(BackspaceTest, RemoveCharWhen2OrMoreChar) {
    auto backspace = Backspace{};

    EXPECT_EQ(1, backspace.execute(12));
}



TEST(BackspaceTest, Return0When1Char) {
    auto backspace = Backspace{};

    EXPECT_EQ(0, backspace.execute(1));
}


TEST(BackspaceTest, PressingRepeatedlyEndsAtZero) {
    auto backspace = Backspace{};

    EXPECT_EQ(2, backspace.execute(26));
    EXPECT_EQ(0, backspace.execute(2));
    EXPECT_EQ(0, backspace.execute(0));
}
