//
// Created by Cruveilher Thomas on 2026/12/05.
//

#ifndef AOC_02_INSTRUCTION_H
#define AOC_02_INSTRUCTION_H
#include <string>

class Instruction {
    public:
    virtual ~Instruction() = default;
    virtual int execute(int currentNumber) = 0;
};

#endif //AOC_02_INSTRUCTION_H
