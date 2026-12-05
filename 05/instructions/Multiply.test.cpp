#include <gtest/gtest.h>

#include "Multiply.h"

TEST(MultiplyTest, MultiplyAsExpected) {
    auto multiply = Multiply{10};

    EXPECT_EQ(100, multiply.execute(10));
}

TEST(MultiplyTest, ZeroStaysZero) {
    auto multiply = Multiply{11};

    EXPECT_EQ(0, multiply.execute(0));
}

TEST(MultiplyTest, MultiplyByMultiDigitNumber) {
    auto multiply = Multiply{11};

    EXPECT_EQ(1353, multiply.execute(123));
}
