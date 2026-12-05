//
// Created by Cruveilher Thomas on 2026/12/05.
//

#ifndef AOC_02_REPLACE_H
#define AOC_02_REPLACE_H
#include <cstddef>
#include <string>

#include "Instruction.h"

class Replace: public Instruction {
public:
    Replace(const int f, const int t): from(f), to(t) {}
    int from;
    int to;
    int execute(int currentNumber) override {
        std::string currentNumberAsString = std::to_string(currentNumber);
        return std::stoi(replaceAll(currentNumberAsString, std::to_string(from), std::to_string(to)));
    }

    std::string replaceAll(std::string str, const std::string &from, const std::string &to)
    {
        std::size_t start_pos = 0;
        while ((start_pos = str.find(from, start_pos)) != std::string::npos)
        {
            str.replace(start_pos, from.length(), to);
            start_pos += to.length(); // Handles case where 'to' is a substring of 'from'
        }
        return str;
    }
};

#endif //AOC_02_REPLACE_H
