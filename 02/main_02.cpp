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
    std::string optimizedPathway = "rvbgyo";

    if (!file.is_open()) {
        std::cout << "Could not open file " << filePath << std::endl;
        exit(-1);
    }
    std::string line;
    int result = 0;
    std::getline(file, line);
    auto optimizedStepCount = std::map<char, int>();

    for (char nextTarget : line) {
        if (!optimizedStepCount.contains(nextTarget)) {
            optimizedStepCount[nextTarget] = 0;
        }
        optimizedStepCount[nextTarget]++;
    }

    char position = -1;
    for (char optimalStep: optimizedPathway) {
        if (optimizedStepCount.contains(optimalStep)) {
            result += pathway.length() * (optimizedStepCount[optimalStep] - 1);
            if (position == 0) {
                result += pathway.find(optimalStep);
            } else if (position == -1) {
                result += 6;
            }
            else {
                result += (pathway.length() - position  + pathway.find(optimalStep));
            }
            position = pathway.find(optimalStep);
        }
    }
    std::cout << result << std::endl;
    file.close();
    return 0;
}
