#include <iostream>
#include "Menu.h"
#include <limits>
#include <utility>
#include "Board.h"
#include "gameplay.h"
#include "ReplayManager.h"

void replayGame();
void saveLastMatch(const std::optional<ReplayManager>& match);

int main() {
    std::vector<std::string> mainOptions = {
        "Play with Other Player",
        "Play with BOT",
        "Replay",
        "Save last completed match",
        "Guide",
        "Exit"
    };

    Menu mainMenu("MAIN MENU", mainOptions);

    std::optional<ReplayManager> lastMatch;

    while (true) {
        mainMenu.display();
        int mainChoice = mainMenu.getUserChoice();

        if (mainChoice == 0) return 0; // End of input.

        switch (mainChoice) {
            case 1:
                if (auto match = playGame()) lastMatch = std::move(match);
                break;

            case 2: {
                std::vector<std::string> botOptions = {
                    "Easy Mode",
                    "Normal Mode",
                    "Hard Mode",
                    "Back to MAIN MENU"
                };
                Menu botMenu("Play with BOT", botOptions);
                bool inBotMenu = true;
                while (inBotMenu) {
                    botMenu.display();
                    int botChoice = botMenu.getUserChoice();
                    if (botChoice == 0) return 0;
                    switch (botChoice) {
                        case 1:
                            std::cout << "Easy Mode selected.\n";
                            if (auto match = playGame(1)) lastMatch = std::move(match);
                            break;
                        case 2:
                            std::cout << "Normal Mode selected.\n";
                            if (auto match = playGame(2)) lastMatch = std::move(match);
                            break;
                        case 3:
                            std::cout << "Hard Mode selected.\n";
                            if (auto match = playGame(3)) lastMatch = std::move(match);
                            break;
                        case 4:
                            std::cout << "Returning to MAIN MENU...\n";
                            inBotMenu = false;
                            break;
                        default:
                            std::cout << "Invalid choice. Please try again.\n";
                            break;
                    }
                }
                break;
            }

            case 3:
                replayGame();
                break;

            case 4:
                saveLastMatch(lastMatch);
                break;

            case 5:
                std::cout << "Guide:\n";
                std::cout << " - The goal is to get 5 marks in a row (horizontal, vertical, or diagonal).\n";
                std::cout << " - Player 1 is 'X', Player 2 (or Bot) is 'O'.\n";
                std::cout << " - Bot Difficulty Levels:\n";
                std::cout << "   * Easy: Bot makes random moves.\n";
                std::cout << "   * Normal: Bot tries to block your winning moves.\n";
                std::cout << "   * Hard: Bot uses advanced strategies to win.\n";
                std::cout << "Press ENTER to return to the menu.\n";
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;

            case 6:
                std::cout << "Exiting game. Goodbye!\n";
                return 0;

            default:
                std::cout << "Invalid choice. Please select a valid option from the menu.\n";
                break;
        }
    }

    return 0;
}

void replayGame() {
    ReplayManager replayManager;
    std::string filename;
    std::cout << "Enter filename to load replay: ";
    if (!std::getline(std::cin, filename) || filename.empty()) return;

    if (!replayManager.loadFromFile(filename)) {
        std::cout << "Failed to load replay.\n";
        return;
    }

    Board board(10); // 10x10 board
    board.display();

    for (const auto &move : replayManager.getMoves()) {
        const auto [row, col, player] = move;
        std::cout << "Replaying move: Player " << player << " at (" << row << ", " << col << ")\n";
        board.placeMark(row, col, player);
        board.display();

    }

    std::cout << "Replay finished.\n";
}


void saveLastMatch(const std::optional<ReplayManager>& match) {
    if (!match) {
        std::cout << "Finish a match before saving.\n";
        return;
    }

    std::string filename;
    std::cout << "Choose a new path for the replay: ";
    if (!std::getline(std::cin, filename) || filename.empty()) return;
    if (match->saveToFile(filename)) {
        std::cout << "Replay saved.\n";
    } else {
        std::cout << "Could not save replay. Choose a new writable path.\n";
    }
}
