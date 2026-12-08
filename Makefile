CXX ?= c++
CPPFLAGS += -Iinclude
CXXFLAGS ?= -O2
CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic
BUILD_DIR := build
CORE := src/Board.cpp src/Bot.cpp src/ReplayManager.cpp
GAME := $(CORE) src/Menu.cpp src/gameplay.cpp src/main.cpp
HEADERS := $(wildcard include/*.h)

.PHONY: all test clean
all: $(BUILD_DIR)/tic-tac-toe

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/tic-tac-toe: $(GAME) $(HEADERS) | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(GAME) $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD_DIR)/regression: tests/regression.cpp $(CORE) $(HEADERS) | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/regression.cpp $(CORE) $(LDFLAGS) $(LDLIBS) -o $@

test: all $(BUILD_DIR)/regression
	$(BUILD_DIR)/regression
	printf '6\n' | $(BUILD_DIR)/tic-tac-toe | grep -q 'Goodbye'
	$(BUILD_DIR)/tic-tac-toe </dev/null >/dev/null
	sh tests/replay_cli.sh $(BUILD_DIR)/tic-tac-toe

clean:
	rm -rf $(BUILD_DIR)
