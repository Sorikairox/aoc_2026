//
// Created by Cruveilher Thomas on 2026/12/01.
//

#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <vector>
#include <string>
#include <filesystem>

int mapWidth = 0;

bool isATree(std::vector<std::string> map, int X, int Y, std::set<std::string> const &widthCoordinatePairs, int vectorX, int vectorY, std::string currentPosition) {

    return !(widthCoordinatePairs.contains(std::to_string(X) + ":" + std::to_string(Y) + ":" + std::to_string(vectorX) + ":" + std::to_string(vectorY) + ":" + currentPosition)) && X >= 0 && Y >= 0 && X < mapWidth && Y < mapWidth && map[Y][X] == '#';
}

int main(int ac, char **av) {
    std::filesystem::path filePath = ac > 1 ? av[1] : INPUT_PATH;
    std::ifstream file(filePath);
    int numberOfSquare = 0;

    if (!file.is_open()) {
        std::cout << "Could not open file " << filePath << std::endl;
        exit(-1);
    }
    std::vector<std::string> map = std::vector<std::string>();
    std::string line;
    while (std::getline(file, line)) {
        map.push_back(line);
    }

    mapWidth = map[0].length();
    int currentX = 0;
    int currentY = 0;
    auto widthCoordinatePair = std::set<std::string>();
    for (int width = (mapWidth - 1); width > 0; width--) {
        currentY = 0;
        while ((currentY) < mapWidth) {
            currentX = 0;
            while ((currentX) < mapWidth) {
                if (map[currentY][currentX] == '#') {
                    if (currentX + width < mapWidth && currentY + width < mapWidth) {
                            if (map[currentY + width][currentX] == '#' &&
                       map[currentY][currentX + width] == '#' &&
                       map[currentY + width][currentX + width ] == '#') {
                                numberOfSquare++;
                       }
                    }

                    for (int potentialVectorX = 1; potentialVectorX < width; potentialVectorX++) {
                        int potentialVectorY = width - potentialVectorX;
                        int potentialTopRightCornerX = currentX + potentialVectorX;
                        int potentialTopRightCornerY = currentY + potentialVectorY;


                        if (isATree(map, potentialTopRightCornerX, potentialTopRightCornerY, widthCoordinatePair, potentialVectorX, potentialVectorY, "TR")) {
                            // std::cout << "found potentially rotated top right end at" <<
                                // potentialTopRightCornerY << ":" << potentialTopRightCornerX << std::endl;

                            int vectorX = potentialTopRightCornerX - currentX;
                            int vectorY = potentialTopRightCornerY - currentY;

                            int potentialBottomRightCornerX = potentialTopRightCornerX - vectorY;
                            int potentialBottomRightCornerY = potentialTopRightCornerY + vectorX;

                            if (isATree(map, potentialBottomRightCornerX,potentialBottomRightCornerY, widthCoordinatePair, potentialVectorX, potentialVectorY, "BR")) {
                                // std::cout << "found potentially rotated bottom right end at" << potentialBottomRightCornerY << ":" <<
                                    // potentialBottomRightCornerX << std::endl;

                                int potentialBottomLeftCornerX = potentialBottomRightCornerX - vectorX;
                                int potentialBottomLeftCornerY = potentialBottomRightCornerY - vectorY;

                                if (isATree(map,potentialBottomLeftCornerX,potentialBottomLeftCornerY, widthCoordinatePair, potentialVectorX, potentialVectorY, "BL")) {
                                    // std::cout << "found potentially rotated bottom left end at" << potentialBottomLeftCornerX << ":" <<
                                    // potentialBottomLeftCornerY << std::endl;

                                    widthCoordinatePair.insert(std::to_string(currentX) + ":" + std::to_string(currentY) + ":" + std::to_string(potentialVectorX) + ":" + std::to_string(potentialVectorY) + ":" + "TL");
                                    widthCoordinatePair.insert(std::to_string(potentialTopRightCornerX) + ":" + std::to_string(potentialTopRightCornerY) + ":" + std::to_string(potentialVectorX) + ":" + std::to_string(potentialVectorY) + ":" + "TR");
                                    widthCoordinatePair.insert(std::to_string(potentialBottomLeftCornerX) + ":" + std::to_string(potentialBottomLeftCornerY) + ":" + std::to_string(potentialVectorX) + ":" + std::to_string(potentialVectorY) + ":" + "BL");
                                    widthCoordinatePair.insert(std::to_string(potentialBottomRightCornerX) + ":" + std::to_string(potentialBottomRightCornerY) + ":" + std::to_string(potentialVectorX) + ":" + std::to_string(potentialVectorY) + ":" + "BR");
                                    numberOfSquare++;
                                }

                            }
                        }
                    }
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
