# AI Tic-Tac-Toe

> A dependency-free C++ terminal game: play five-in-a-row against a friend or an AI on a 10 × 10 board.

Local multiplayer, three bot difficulty levels, and a file-based replay viewer share the same board rules. There is no account, network service, or external game engine.

## Quick start

**Requires:** a C++17 compiler and GNU Make. Use a terminal on Linux, macOS, or Windows with WSL.

```sh
make
./build/tic-tac-toe
```

Choose a mode, then enter the row and column as two zero-based numbers, such as `4 6`. Five marks in a horizontal, vertical, or diagonal line wins.

| Mode | How it plays |
| --- | --- |
| Two players | Alternate turns locally as X and O. |
| Easy | Selects a random empty square. |
| Normal | Blocks an immediate opposing win when one is available. |
| Hard | Prioritizes an immediate win and uses bounded minimax with alpha–beta pruning to score replies. |

## Save and replay a match

After a completed match, choose **Save last completed match** and enter a new file path. The game never overwrites an existing replay. Choose **Replay** and provide a text file with one `row column mark` move per line:

```text
0 0 X
1 2 O
0 1 X
```

The viewer rejects malformed, out-of-bounds, and overlapping moves. Saving is explicit, and the most recent completed match stays in memory until you exit. Player statistics are not tracked.

## Code and verification

- [Board](src/Board.cpp) owns cell state and five-in-a-row detection.
- [Bot](src/Bot.cpp) selects moves. [ReplayManager](src/ReplayManager.cpp) loads and validates move lists.
- [Gameplay](src/gameplay.cpp) coordinates turns; [the menu](src/Menu.cpp) handles input.

```sh
make test
```

The Linux build and regression test ran successfully. [Regression cases](tests/regression.cpp) cover bot choices, board rules, and replay validation; the Make target also checks menu startup and exit.
