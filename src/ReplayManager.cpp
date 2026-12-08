#include "ReplayManager.h"
#include <array>
#include <fstream>
#include <sstream>
#include <tuple>
#include <iostream>

void ReplayManager::recordMove(int row, int col, char player) {
    moves.emplace_back(row, col, player);
}

void ReplayManager::saveToFile(const std::string &filename) {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cerr << "Failed to open file for writing: " << filename << "\n";
        return;
    }
    std::cout << "Replay saved to: " << filename << "\n"; // Print save location
    for (const auto &move : moves) {
        outFile << std::get<0>(move) << " " << std::get<1>(move) << " " << std::get<2>(move) << "\n";
    }
    outFile.close();
}


bool ReplayManager::loadFromFile(const std::string &filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cerr << "Failed to open file for reading: " << filename << "\n";
        return false;
    }

    constexpr int boardSize = 10;
    std::array<std::array<bool, boardSize>, boardSize> occupied{};
    decltype(moves) parsed;
    std::string line;
    while (std::getline(inFile, line)) {
        std::istringstream fields(line);
        int row, col;
        char player;
        std::string extra;
        if (!(fields >> row >> col >> player) || fields >> extra ||
            row < 0 || row >= boardSize || col < 0 || col >= boardSize ||
            (player != 'X' && player != 'O') || occupied[row][col]) {
            return false;
        }
        occupied[row][col] = true;
        parsed.emplace_back(row, col, player);
    }
    if (inFile.bad() || parsed.empty()) return false;
    moves.swap(parsed);
    return true;
}

const std::vector<std::tuple<int, int, char>>& ReplayManager::getMoves() const {
    return moves;
}
