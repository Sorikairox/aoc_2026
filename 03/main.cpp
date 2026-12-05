//
// Created by Cruveilher Thomas on 2026/12/01.
//

#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include <filesystem>

int main(int ac, char **av) {
    std::filesystem::path filePath = ac > 1 ? av[1] : INPUT_PATH;
    std::ifstream file(filePath);
    int numberOfSquare = 0;

    if (!file.is_open()) {
        std::cout << "Could not open file " << filePath << std::endl;
        exit(-1);
    }
    int mapWidth;
    std::vector<std::string> map = std::vector<std::string>();
    std::string line;
    while (std::getline(file, line)) {
        map.push_back(line);
    }

    mapWidth = map[0].length();
    int currentX = 0;
    int currentY = 0;
    for (int width = (mapWidth - 1); width > 0; width--) {
        currentY = 0;
        while ((currentY + width) < mapWidth) {
        currentX = 0;
            while ((currentX + width) < mapWidth) {
                if (map[currentY][currentX] == '#' &&
                    map[currentY + width][currentX] == '#' &&
                    map[currentY][currentX + width] == '#' &&
                    map[currentY + width][currentX + width ] == '#') {
                    numberOfSquare++;
                }
                currentX++;
            }
            currentY++;
        }
    }

    std::cout << numberOfSquare << std::endl;
    file.close();
    return 0;
}
