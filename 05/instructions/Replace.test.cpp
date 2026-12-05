#include <gtest/gtest.h>

#include "Replace.h"

TEST(ReplaceTest, ReplaceAsExpected) {
    auto replace = Replace{1, 8};

    EXPECT_EQ(808, replace.execute(101));
}

TEST(ReplaceTest, ReplaceZero) {
    auto replace = Replace{0, 8};

    EXPECT_EQ(8, replace.execute(0));
}
