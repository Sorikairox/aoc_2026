//
// Created by Cruveilher Thomas on 2026/12/05.
//

#ifndef AOC_02_INSTRUCTION_H
#define AOC_02_INSTRUCTION_H
#include <string>
#include <utility>

class Instruction {
    public:
    std::string button;
    virtual ~Instruction() = default;
    virtual int execute(int currentNumber) = 0;
    Instruction *setButton(std::string command) {
        this->button = std::move(command);
        return this;
    };
};

#endif //AOC_02_INSTRUCTION_H
