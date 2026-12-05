//
// Created by Cruveilher Thomas on 2026/12/01.
//

#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include <filesystem>
#include <regex>

std::string replaceAll(std::string str, const std::string &from, const std::string &to)
{
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != std::string::npos)
    {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length(); // Handles case where 'to' is a substring of 'from'
    }
    return str;
}


void findShortestSequence(int &numberOfInstruction, std::string line) {
    int sequenceSize = 1;
    while (true) {
        bool allEqual = true;
        std::vector<std::string> words = std::vector<std::string>();
        for (int i = 0; i < line.length(); i++) {

            int wordIndex = i / sequenceSize;
            if (i % sequenceSize == 0) {
                words.emplace_back("");
            }
            int charIndex = i % sequenceSize;
            words[wordIndex] = words[wordIndex] + line[i];
            if (i >= sequenceSize) {
                for (int j = 0; j < i / sequenceSize; j++) {
                    if (
                        words[j][charIndex] != '?' && words[wordIndex][charIndex] != '?' &&
                        words[j][charIndex] != words[wordIndex][charIndex]) {
                        allEqual = false;
                    }
                }
            }
            if (!allEqual) {
                break;
            }
        }
        if (allEqual) {
            numberOfInstruction += sequenceSize;
            break;
        }
        sequenceSize++;
    }
}

int main(int ac, char **av) {
    std::filesystem::path filePath = ac > 1 ? av[1] : INPUT_PATH;
    std::ifstream file(filePath);
    int numberOfInstruction = 0;

    if (!file.is_open()) {
        std::cout << "Could not open file " << filePath << std::endl;
        exit(-1);
    }
    std::string line;
    std::string completeBarcode = "";
    while (std::getline(file, line)) {
        // part 01
        // findShortestSequence(numberOfInstruction, line);

        completeBarcode += line;
    }

    findShortestSequence(numberOfInstruction, completeBarcode);


    std::cout << numberOfInstruction << std::endl;
    file.close();
    return 0;
}
