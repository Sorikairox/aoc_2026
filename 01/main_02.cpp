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

    if (!file.is_open()) {
        std::cout << "Could not open file " << filePath << std::endl;
        exit(-1);
    }
    std::string line;
    auto map = std::map<std::string, int>();
    auto occurenceMap = std::map<int, std::set<std::string> >();
    while (std::getline(file, line)) {
        std::cout << line;
        if (!map.contains(line)) {
            map[line] = 0;
        }
        std::cout << ":" << map[line] << std::endl;
        map[line] += 1;
        if (!occurenceMap.contains(map[line])) {
            occurenceMap[map[line]] = std::set<std::string>();
        }
        if (map[line] - 1 > 0) {
            occurenceMap[map[line] - 1].erase(line);
        }
        occurenceMap[map[line]].insert(line);
    }

    unsigned int mostOccurenceKey = 1;
    unsigned int countedOccurence = 0;;
    // get last 3 from occurence Map
    auto mostOccurenceIterator = occurenceMap.begin();

    while (countedOccurence < 3) {
        for (const std::string &keyToMultiply: mostOccurenceIterator->second) {
            mostOccurenceKey *= std::stoi(keyToMultiply);
            countedOccurence++;
        }
        ++mostOccurenceIterator;
    }

    std::cout << mostOccurenceKey << std::endl;
    file.close();
    return 0;
}
