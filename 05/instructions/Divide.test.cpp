#include <gtest/gtest.h>

#include "Divide.h"

TEST(DivideTest, DivideAsExpected) {
    auto divide = Divide{5};

    EXPECT_EQ(2, divide.execute(10));
}

TEST(DivideTest, RoundsDown) {
    auto divide = Divide{7};

    EXPECT_EQ(16, divide.execute(118));
    EXPECT_EQ(2, divide.execute(16));
}
