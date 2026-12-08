# AI Tic-Tac-Toe

A dependency-free C++ terminal game for two local players or one player against a bot. Play on a 10×10 board; five matching marks in a row, column, or diagonal wins.

## Build and run

Install a C++17 compiler and GNU Make. On Linux, macOS, or a Windows Unix-compatible shell such as WSL:

```sh
make
./build/tic-tac-toe
make test
```

Rows and columns are zero-based. Easy chooses a random valid move, Normal blocks immediate winning moves, and Hard evaluates legal responses with a bounded minimax search and prioritizes immediate wins. The test target covers bot decisions, replay validation, and menu startup/exit.

## Replay

Select **Replay** and enter a path to a text file with one `row column mark` move per line, for example:

```text
0 0 X
1 2 O
```

The replay player rejects malformed, out-of-bounds and overlapping moves. The game does not currently save matches automatically or track player statistics.
