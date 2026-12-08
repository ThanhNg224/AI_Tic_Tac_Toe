#include "ReplayManager.h"
#include <array>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <tuple>
#include <iostream>

void ReplayManager::recordMove(int row, int col, char player) {
    moves.emplace_back(row, col, player);
}

bool ReplayManager::saveToFile(const std::string &filename) const {
    if (moves.empty()) return false;
    std::ostringstream formatted;
    for (const auto &[row, col, mark] : moves) {
        formatted << row << ' ' << col << ' ' << mark << '\n';
    }
    const std::string data = formatted.str();
    // C11 exclusive create mode: an existing path, including a symlink, is not overwritten.
    std::FILE* file = std::fopen(filename.c_str(), "wx");
    if (!file) return false;
    const bool written = std::fwrite(data.data(), 1, data.size(), file) == data.size();
    const bool closed = std::fclose(file) == 0;
    return written && closed;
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
