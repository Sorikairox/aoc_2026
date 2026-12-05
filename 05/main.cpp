//
// Created by Cruveilher Thomas on 2026/12/01.
//


#include <filesystem>
#include <fstream>
#include <iostream>
#include <ranges>
#include <vector>

#include "instructions/Factory.h"
#include "instructions/Instruction.h"


int main(int ac, char **av) {
    std::filesystem::path filePath = ac > 1 ? av[1] : INPUT_PATH;
    std::ifstream file(filePath);
    int allPossibleNumberSum = 0;

    if (!file.is_open()) {
        std::cout << "Could not open file " << filePath << std::endl;
        exit(-1);
    }
    std::string allPossibleInstructions;
    std::getline(file, allPossibleInstructions);
    auto commandStringVector = allPossibleInstructions
             | std::views::split(' ')
             | std::ranges::to<std::vector<std::string>>();
    auto instructions = std::vector<Instruction *>();

    for (const auto& command: commandStringVector ) {
        instructions.push_back(InstructionFactory::FromString(std::string(command)));
    }


    std::cout << allPossibleNumberSum << std::endl;
    file.close();
    return 0;
}
