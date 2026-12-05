//
// Created by Cruveilher Thomas on 2026/12/05.
//

#ifndef AOC_02_APPEND_H
#define AOC_02_APPEND_H
#include <string>

#include "Instruction.h"


class Append: public Instruction {
public:
    Append(int n): number(n) {};

    int number;
    int execute(int currentNumber) override {
        std::string currentNumberAsString = std::to_string(currentNumber);
        currentNumberAsString += std::to_string(this->number);
        return std::stoi(currentNumberAsString);
    }
};

#endif //AOC_02_APPEND_H
