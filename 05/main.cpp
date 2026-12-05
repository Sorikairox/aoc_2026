//
// Created by Cruveilher Thomas on 2026/12/01.
//


#include <filesystem>
#include <fstream>
#include <iostream>
#include <ranges>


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
    auto instructions = std::views::split(allPossibleInstructions, ' ');

    std::cout << allPossibleNumberSum << std::endl;
    file.close();
    return 0;
}
