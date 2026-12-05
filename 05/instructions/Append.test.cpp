#include <gtest/gtest.h>

#include "Append.h"

TEST(AppendTest, AppendToExistingNumber) {
    auto append = Append(5);

    EXPECT_EQ(95, append.execute(9));
}


TEST(AppendTest, AppendToZero) {
    auto append = Append(5);

    EXPECT_EQ(5, append.execute(0));
}

TEST(AppendTest, PressingTwiceAppendsTwice) {
    auto append = Append(3);

    EXPECT_EQ(3, append.execute(0));
    EXPECT_EQ(33, append.execute(3));
}
