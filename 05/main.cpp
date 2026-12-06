//
// Created by Cruveilher Thomas on 2026/12/01.
//


#include <filesystem>
#include <fstream>
#include <iostream>
#include <ranges>
#include <set>
#include <vector>

#include "instructions/Factory.h"
#include "instructions/Instruction.h"

// 01
const int MAX_DEPTH = 2;

std::set<int> runInstructionsTree(std::vector<Instruction *> instructions, int instructionToRunIndex, int depth = 0, int currentNumber = 0, std::string instructionTree = "") {
    Instruction *currentInstruction = instructions.at(instructionToRunIndex);
    int currentInstructionResult = currentInstruction->execute(currentNumber);

    instructionTree += currentInstruction->button;
    if (depth == MAX_DEPTH) {
        std::cout << instructionTree << currentInstructionResult << std::endl;
        return std::set{currentInstructionResult};
    }


    auto allPotentialNextInstructionResult = std::set<int>{currentInstructionResult};
    for (int instructionIndex = 0; instructionIndex < instructions.size(); instructionIndex++) {
        int localDepth = depth + 1;
        allPotentialNextInstructionResult.merge(runInstructionsTree(instructions, instructionIndex, localDepth, currentInstructionResult, instructionTree ));
    }

    return allPotentialNextInstructionResult;
}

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

    auto allPossibleNumberSet = std::set<int>();
    for (int instructionIndex = 0; instructionIndex < instructions.size(); instructionIndex++) {
            allPossibleNumberSet.merge(runInstructionsTree(instructions, instructionIndex, 0));
    }
    for (int result: allPossibleNumberSet) {
        // std::cout << result << std::endl;
        allPossibleNumberSum += result;
    }
    std::cout << allPossibleNumberSum << std::endl;
    file.close();
    return 0;
}

