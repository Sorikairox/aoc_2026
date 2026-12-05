//
// Created by Cruveilher Thomas on 2026/12/05.
//

#ifndef AOC_02_MULTIPLY_H
#define AOC_02_MULTIPLY_H
#include "Instruction.h"

class Multiply: public Instruction {
public:
    Multiply(int n): number(n) {};
    int number;
    int execute(int currentNumber) override {
        return currentNumber * number;
    }
};
#endif //AOC_02_MULTIPLY_H
