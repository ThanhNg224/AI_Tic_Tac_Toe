#include "Bot.h"
#include <random>
#include <chrono>
#include <limits>
#include <algorithm>

// Constructor
Bot::Bot(int difficulty, char botMark, char humanMark)
    : difficulty(difficulty), botMark(botMark), humanMark(humanMark) {}

std::pair<int,int> Bot::getMove(const Board &board) {
    switch (difficulty) {
        case 1:
            return getEasyMove(board);
        case 2:
            return getNormalMove(board);
        case 3:
            return getHardMove(board);
        default:
            return getEasyMove(board);
    }
}

// Easy mode: random move
std::pair<int,int> Bot::getEasyMove(const Board &board) {
    std::vector<std::pair<int,int>> emptyCells;
    int size = board.getSize();

    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            if (board.isCellEmpty(r, c)) {
                emptyCells.push_back({r, c});
            }
        }
    }

    if (!emptyCells.empty()) {
        unsigned seed = (unsigned)std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 gen(seed);
        std::uniform_int_distribution<int> dist(0, (int)emptyCells.size()-1);
        return emptyCells[dist(gen)];
    }

    return {-1, -1}; // No moves available
}

// Normal mode:
// 1. Check if human is about to win (has a move that would create a 5 in a row).
// 2. If yes, block it.
// 3. Else, random move.
std::pair<int,int> Bot::getNormalMove(const Board &board) {
    int blockRow, blockCol;
    if (canBlockWin(board, blockRow, blockCol)) {
        return {blockRow, blockCol};
    }
    // else random
    return getEasyMove(board);
}

// Check if we can block a winning move of the human
bool Bot::canBlockWin(const Board &board, int &outRow, int &outCol) {
    int size = board.getSize();
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            if (board.isCellEmpty(r, c)) {
                // Simulate human placing here
                Board temp = board;
                temp.placeMark(r, c, humanMark);
                if (temp.checkForWin(humanMark)) {
                    outRow = r;
                    outCol = c;
                    return true;
                }
            }
        }
    }
    return false;
}

// Hard mode: Use minimax
// We'll do a shallow search (depth=1 or 2) due to complexity
std::pair<int,int> Bot::getHardMove(const Board &board) {
    int bestScore = std::numeric_limits<int>::min();
    std::pair<int,int> bestMove = {-1, -1};
    int size = board.getSize();

    // Try all moves for the bot
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            if (board.isCellEmpty(r, c)) {
                Board temp = board;
                temp.placeMark(r, c, botMark);
                if (temp.checkForWin(botMark)) return {r, c};
                // Search each legal response on a clean board.
                int score = minimax(temp, 1, false, std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
                if (score > bestScore) {
                    bestScore = score;
                    bestMove = {r, c};
                }
            }
        }
    }

    // If no move found (unlikely), fallback to easy
    if (bestMove.first == -1) {
        return getEasyMove(board);
    }

    return bestMove;
}

// Minimax function
int Bot::minimax(Board board, int depth, bool isMaximizing, int alpha, int beta) {
    // Check if game ended or max depth reached
    if (board.checkForWin(botMark)) return 1000 - depth;
    if (board.checkForWin(humanMark)) return -1000 + depth;

    if (depth == 0) {
        return evaluateBoard(board);
    }

    int size = board.getSize();
    if (isMaximizing) {
        int bestScore = std::numeric_limits<int>::min();
        for (int r = 0; r < size; ++r) {
            for (int c = 0; c < size; ++c) {
                if (board.isCellEmpty(r, c)) {
                    board.placeMark(r, c, botMark);
                    int score = minimax(board, depth-1, false, alpha, beta);
                    board.removeMark(r, c);
                    bestScore = std::max(bestScore, score);
                    alpha = std::max(alpha, score);
                    if (beta <= alpha) {
                        return bestScore; // alpha-beta pruning
                    }
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = std::numeric_limits<int>::max();
        for (int r = 0; r < size; ++r) {
            for (int c = 0; c < size; ++c) {
                if (board.isCellEmpty(r, c)) {
                    board.placeMark(r, c, humanMark);
                    int score = minimax(board, depth-1, true, alpha, beta);
                    board.removeMark(r, c);
                    bestScore = std::min(bestScore, score);
                    beta = std::min(beta, score);
                    if (beta <= alpha) {
                        return bestScore; 
                    }
                }
            }
        }
        return bestScore;
    }
}

// Simple evaluation function
// We'll just count potential fives for bot and human and use (botPotential - humanPotential).
int Bot::evaluateBoard(const Board &board) const {
    int botScore = countPotentialFives(board, botMark);
    int humanScore = countPotentialFives(board, humanMark);
    return botScore - humanScore;
}

// Count how many potential lines of 5 the given mark could form
// This is a naive approach: we scan the board and check every line of length 5.
int Bot::countPotentialFives(const Board &board, char mark) const {
    int size = board.getSize();
    int count = 0;
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            // Check horizontal, vertical, diag-down-right, diag-down-left
            if (canFormFive(board, r, c, 0, 1, mark)) count++;
            if (canFormFive(board, r, c, 1, 0, mark)) count++;
            if (canFormFive(board, r, c, 1, 1, mark)) count++;
            if (canFormFive(board, r, c, 1, -1, mark)) count++;
        }
    }
    return count;
}

// Check if from (startR, startC) in direction (dR, dC) we can form a line of 5 for 'mark' without interruption.
bool Bot::canFormFive(const Board &board, int startR, int startC, int dR, int dC, char mark) const {
    int size = board.getSize();
    for (int i = 0; i < 5; ++i) {
        const int row = startR + i * dR;
        const int col = startC + i * dC;
        if (row < 0 || row >= size || col < 0 || col >= size) return false;
        const char cell = board.getCell(row, col);
        if (cell != ' ' && cell != mark) return false;
    }
    return true;
}

bool Bot::isMoveWinning(Board board, int r, int c, char mark) {
    // Place mark temporarily and check for win
    board.placeMark(r,c,mark);
    return board.checkForWin(mark);
}
