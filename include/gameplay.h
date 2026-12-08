#ifndef GAMEPLAY_H
#define GAMEPLAY_H

#include "ReplayManager.h"
#include <optional>

// No recording is returned when input is interrupted before the match finishes.
std::optional<ReplayManager> playGame(std::optional<int> botDifficulty = std::nullopt);

#endif
