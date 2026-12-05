//
// Created by Cruveilher Thomas on 2026/12/05.
//

#ifndef AOC_02_OCTAL_H
#define AOC_02_OCTAL_H
#include <charconv>
#include <cstdlib>

#include "Instruction.h"

class Octal: public Instruction {
public:
    int execute(int currentNumber) override {
        const size_t buf_size = 10;
        char buf[buf_size]{};
        std::to_chars(buf, buf + buf_size, currentNumber, 8);
        return std::atoi(buf);
    }
};

#endif //AOC_02_OCTAL_H
