#include <gtest/gtest.h>

#include "Octal.h"

TEST(OctalTest, ReturnIntFromOctalRepresentation) {
    auto octal = Octal{};

    EXPECT_EQ(173, octal.execute(123));
    EXPECT_EQ(255, octal.execute(173));
}
