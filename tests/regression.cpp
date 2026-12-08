#include "Board.h"
#include "Bot.h"
#include "ReplayManager.h"

#include <cassert>
#include <fstream>
#include <utility>

int main() {
    Board board;
    assert(!board.isCellEmpty(-1, 0));
    for (int col = 0; col < 4; ++col) assert(board.placeMark(2, col, 'X'));
    const auto expected = std::make_pair(2, 4);
    assert(Bot(2, 'O', 'X').getMove(board) == expected);
    assert(Bot(3, 'O', 'X').getMove(board) == expected);
    assert(board.isCellEmpty(2, 4));
    assert(board.placeMark(2, 4, 'X'));
    assert(board.checkForWin('X'));
    assert(board.removeMark(2, 4));
    assert(!board.checkForWin('X'));
    for (int col = 0; col < 4; ++col) assert(board.placeMark(5, col, 'O'));
    assert(Bot(3, 'O', 'X').getMove(board) == std::make_pair(5, 4));

    constexpr auto replayFile = "build/test-replay.txt";
    { std::ofstream replay(replayFile); replay << "0 0 X\n1 2 O\n"; }
    ReplayManager replay;
    assert(replay.loadFromFile(replayFile));
    assert(replay.getMoves().size() == 2);
    { std::ofstream wrong(replayFile); wrong << "0 0 X\n0 0 O\n"; }
    assert(!replay.loadFromFile(replayFile));
    assert(replay.getMoves().size() == 2);
}
