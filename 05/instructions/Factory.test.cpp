#include <gtest/gtest.h>

#include <memory>

#include "Factory.h"

TEST(FactoryTest, CreateDivide) {
    std::unique_ptr<Instruction> instruction(InstructionFactory::FromString("[/4]"));
    EXPECT_NE(dynamic_cast<Divide *>(instruction.get()), nullptr);
}

TEST(FactoryTest, CreateDivideWithParsedValue) {
    std::unique_ptr<Instruction> instruction(InstructionFactory::FromString("[/7]"));
    ASSERT_NE(dynamic_cast<Divide *>(instruction.get()), nullptr);
    EXPECT_EQ(16, instruction->execute(118));
}

TEST(FactoryTest, CreateAppend) {
    std::unique_ptr<Instruction> instruction(InstructionFactory::FromString("[3]"));
    ASSERT_NE(dynamic_cast<Append *>(instruction.get()), nullptr);
    EXPECT_EQ(33, instruction->execute(3));
}

TEST(FactoryTest, CreateMultiply) {
    std::unique_ptr<Instruction> instruction(InstructionFactory::FromString("[*11]"));
    ASSERT_NE(dynamic_cast<Multiply *>(instruction.get()), nullptr);
    EXPECT_EQ(1353, instruction->execute(123));
}

TEST(FactoryTest, CreateReplace) {
    std::unique_ptr<Instruction> instruction(InstructionFactory::FromString("[1->8]"));
    ASSERT_NE(dynamic_cast<Replace *>(instruction.get()), nullptr);
    EXPECT_EQ(808, instruction->execute(101));
}

TEST(FactoryTest, CreateOctal) {
    std::unique_ptr<Instruction> instruction(InstructionFactory::FromString("[oct]"));
    ASSERT_NE(dynamic_cast<Octal *>(instruction.get()), nullptr);
    EXPECT_EQ(173, instruction->execute(123));
}

TEST(FactoryTest, CreateBackspace) {
    std::unique_ptr<Instruction> instruction(InstructionFactory::FromString("[bksp]"));
    ASSERT_NE(dynamic_cast<Backspace *>(instruction.get()), nullptr);
    EXPECT_EQ(2, instruction->execute(26));
}
