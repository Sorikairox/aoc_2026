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
        Instruction *instruction;
        if (button.length() == 3) {
            instruction = new Append(std::stoi(&(button[1])));
        }
        else if (button[1] == '*')
            instruction = new Multiply(std::stoi(&(button[2])));
        else if (button[1] == '/')
            instruction = new Divide(std::stoi(&(button[2])));

        else if (button == "[oct]") {
            instruction = new Octal();
        }

        else if (button == "[bksp]") {
            instruction = new Backspace();
        }
        else {
            instruction = new Replace(std::stoi(&(button[1])), std::stoi(&(button[4])));
        }
        instruction->setButton(button);
        return instruction;
    }
};

#endif //AOC_02_FACTORY_H
