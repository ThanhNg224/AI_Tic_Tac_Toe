#include "gameplay.h"
#include "Board.h"
#include "Bot.h"

#include <iostream>
#include <limits>
#include <tuple>

std::optional<ReplayManager> playGame(std::optional<int> botDifficulty) {
    Board board;
    ReplayManager replay;
    const auto maxMoves = static_cast<std::size_t>(board.getSize() * board.getSize());
    std::optional<Bot> bot;
    if (botDifficulty) bot.emplace(*botDifficulty, 'O', 'X');

    char player = 'X';
    board.display();
    while (replay.getMoves().size() < maxMoves) {
        int row, col;
        if (bot && player == 'O') {
            std::cout << "Bot (O) is thinking...\n";
            std::tie(row, col) = bot->getMove(board);
            if (!board.isCellEmpty(row, col)) {
                std::cout << "Bot did not return a legal move. Match not saved.\n";
                return std::nullopt;
            }
        } else {
            std::cout << "Player " << player << ", enter row and col: ";
            if (!(std::cin >> row >> col)) {
                if (std::cin.eof() || std::cin.bad()) return std::nullopt;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Please enter two integers.\n";
                continue;
            }
        }

        if (!board.placeMark(row, col, player)) continue;
        replay.recordMove(row, col, player);
        board.display();
        if (board.checkForWin(player)) {
            std::cout << (bot && player == 'O' ? "Bot (O)" : player == 'X' ? "Player X" : "Player O")
                      << " wins!\n";
            return replay;
        }
        player = player == 'X' ? 'O' : 'X';
    }

    std::cout << "It's a draw! No more moves left.\n";
    return replay;
}
