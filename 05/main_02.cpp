//
// Created by Cruveilher Thomas on 2026/12/01.
//


#include <filesystem>
#include <fstream>
#include <iostream>
#include <queue>
#include <ranges>
#include <set>
#include <vector>

#include "instructions/Factory.h"
#include "instructions/Instruction.h"

// 01
const int MAX_DEPTH = 3;
auto allPossibleNumberSet = std::set<int>();
auto skippedNumberSet = std::set<int>();

void runInstructionsTree(std::vector<Instruction *> instructions, int instructionToRunIndex, int currentNumber = 0, std::string instructionTree = "") {
    Instruction *currentInstruction = instructions.at(instructionToRunIndex);
    int currentInstructionResult = currentInstruction->execute(currentNumber);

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

    std::set<int> visited{0};
    std::queue<int> toVisit;
    toVisit.push(0);

    while (!toVisit.empty()) {
        int current = toVisit.front();
        toVisit.pop();
        for (Instruction *instruction : instructions) {
            int next = instruction->execute(current);
            if (next > 9999) continue;              // button does nothing
            if (visited.insert(next).second) {      // true only the first time
                toVisit.push(next);
            }
        }
    }

    for (int result: visited) {
        // std::cout << result << std::endl;
        allPossibleNumberSum += result;
    }
    std::cout << allPossibleNumberSum << std::endl;
    file.close();
    return 0;
}

