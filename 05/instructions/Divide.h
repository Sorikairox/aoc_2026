//
// Created by Cruveilher Thomas on 2026/12/05.
//

#ifndef AOC_02_DIVIDE_H
#define AOC_02_DIVIDE_H

#include "./Instruction.h"

class Divide: public Instruction {
public:
    Divide(int number): number(number) {};
    int number;
    int execute(int currentNumber) override {
        return currentNumber / number;
    }
};

#endif //AOC_02_DIVIDE_H
