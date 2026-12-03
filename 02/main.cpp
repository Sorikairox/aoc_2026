//
// Created by Cruveilher Thomas on 2026/12/01.
//

#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <filesystem>

int main(int ac, char **av) {
    std::filesystem::path filePath = ac > 1 ? av[1] : INPUT_PATH;
    std::ifstream file(filePath);
    std::string pathway = "roygbv";

    if (!file.is_open()) {
        std::cout << "Could not open file " << filePath << std::endl;
        exit(-1);
    }
    std::string line;
    int result = 0;
    int currentPosition = 0;
    int targetPosition = 0;
    std::getline(file, line);
    for (char nextTarget : line) {
        targetPosition = pathway.find(nextTarget);
        if (targetPosition == currentPosition) {
            result += pathway.length();
        } else if (targetPosition < currentPosition) {
            result += pathway.length() - currentPosition  + targetPosition;
        }
        else {
            result += targetPosition -currentPosition;
        }
        currentPosition = targetPosition;
    }

    std::cout << result << std::endl;
    file.close();
    return 0;
}
