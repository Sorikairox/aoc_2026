//
// Created by Cruveilher Thomas on 2026/12/05.
//

#ifndef AOC_02_BACKSPACE_H
#define AOC_02_BACKSPACE_H
#include "Instruction.h"

class Backspace: public Instruction {
    public:
     Backspace() = default;
        int execute(int currentNumber) override {
            const std::string currentNumberAsString = std::to_string(currentNumber);
            if (currentNumberAsString.length() == 1) {
                return 0;
            }
            return std::stoi(currentNumberAsString.substr(0, currentNumberAsString.length() - 1));
        }
};

#endif //AOC_02_BACKSPACE_H
