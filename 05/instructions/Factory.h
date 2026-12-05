//
// Created by Cruveilher Thomas on 2026/12/05.
//

#ifndef AOC_02_FACTORY_H
#define AOC_02_FACTORY_H
#include "Append.h"
#include "Backspace.h"
#include "Divide.h"
#include "Instruction.h"
#include "Multiply.h"
#include "Octal.h"
#include "Replace.h"

class InstructionFactory {
    public:
    static Instruction *FromString(std::string button) {
        if (button.length() == 3) {
            return new Append(std::stoi(&(button[1])));
        }
        if (button[1] == '*')
                return new Multiply(std::stoi(&(button[2])));
        if (button[1] == '/')
            return new Divide(std::stoi(&(button[2])));

        if (button == "[oct]") {
            return new Octal();
        }

        if (button == "[bksp]") {
            return new Backspace();
        }

        return new Replace(std::stoi(&(button[1])), std::stoi(&(button[4])));
    }
};

#endif //AOC_02_FACTORY_H
