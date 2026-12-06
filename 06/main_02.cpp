//
// Created by Cruveilher Thomas on 2026/12/01.
//


#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <vector>
#include <ranges>

int lightInTheMiddleID = 0;


class Light {
    public:
        explicit Light(int d): id(d) {}
        int id;
        std::set<Light *> connections;
        std::map<int, int> distanceFromCorner;
        void addConnection(Light *connectedLight) {
            connections.insert(connectedLight);
        }
};

void checkIfMiddle(Light *light) {
    if (light->distanceFromCorner.size() == 4) {
        int previousCornerDistance = -1;
        for (auto [cornerId, distance]: light->distanceFromCorner) {
            if (previousCornerDistance == -1) {
                previousCornerDistance = distance;
            } else {
                if (previousCornerDistance != distance) {
                    return;
                }
            }
        }
        lightInTheMiddleID = light->id;
    }
}

void computeDistanceFromCorner(Light *corner, Light *light, int currentDistance, std::set<int> *comingFromId) {
    if (comingFromId->contains(light->id)) {
        if (light->distanceFromCorner[corner->id] > currentDistance) {
            light->distanceFromCorner[corner->id] = currentDistance;
            int nextDistance = ++currentDistance;
            for (const auto connection: light->connections) {
                    computeDistanceFromCorner(corner, connection, nextDistance, comingFromId);
            }
        }
        checkIfMiddle(light);
        return;
    }

    if (light->distanceFromCorner.contains(corner->id) && light->distanceFromCorner[corner->id] < currentDistance ) {
        checkIfMiddle(light);
        return;
    }
    light->distanceFromCorner[corner->id] = currentDistance;
    int nextDistance = ++currentDistance;
    comingFromId->insert(light->id);
    for (const auto connection: light->connections) {
            computeDistanceFromCorner(corner, connection, nextDistance, comingFromId);
    }
    checkIfMiddle(light);
}

void addOrRemoveFromCorners(std::map<int, Light *> *corners, int currentId, Light *currentLight) {
    if (currentLight->connections.size() == 2) {
        corners->insert({currentId, currentLight});
    } else if (currentLight->connections.size() == 3) {
        corners->erase(currentId);
    }
}

int main(int ac, char **av) {
    std::filesystem::path filePath = ac > 1 ? av[1] : INPUT_PATH;
    std::ifstream file(filePath);
    auto lightsByIdMap = std::map<int, Light *>();
    if (!file.is_open()) {
        std::cout << "Could not open file " << filePath << std::endl;
        exit(-1);
    }
    std::string currentConnection;
    std::map<int, Light *> corners;
    while (std::getline(file, currentConnection)) {
        auto ids = currentConnection
                 | std::views::split('-')
                 | std::ranges::to<std::vector<std::string>>();
        int currentId = std::stoi(ids[0]);
        auto connectionIds = ids[1] | std::views::split(',')
                 | std::ranges::to<std::vector<std::string>>();
        Light *currentLight;
        if (!lightsByIdMap.contains(currentId)) {
            currentLight = new Light(currentId);
            lightsByIdMap[currentId] = currentLight;
        } else {
            currentLight = lightsByIdMap[currentId];
        }
        for (auto connectedLightIdAsString: connectionIds) {
            Light *connectedLight;
            int connectedLightId = std::stoi(connectedLightIdAsString);
            if (!lightsByIdMap.contains(connectedLightId)) {
                connectedLight = new Light(connectedLightId);
                lightsByIdMap[connectedLightId] = connectedLight;
            } else {
                connectedLight = lightsByIdMap[connectedLightId];
            }
            currentLight->addConnection(connectedLight);
            connectedLight->addConnection(currentLight);
            addOrRemoveFromCorners(&corners, currentId, currentLight);
            addOrRemoveFromCorners(&corners, connectedLightId, connectedLight);
        }
    }
    for (auto [id, light]: corners) {
            for (auto connection: light->connections) {
                std::set<int> comingFromId = {light->id};
                computeDistanceFromCorner(light, connection, 1, &comingFromId);
            }
    }

    std::cout << lightInTheMiddleID << std::endl;
    file.close();
    return 0;
}

