# Fallback Makefile para compilar e testar o núcleo headless quando CMake não estiver disponível
CXX := g++
CXXFLAGS := -std=c++17 -O2 -g -Wall -Wextra -Wpedantic -Isrc

CORE_SRCS := \
	src/world/TileMap.cpp \
	src/world/Scenario.cpp \
	src/systems/Navigation.cpp \
	src/systems/HeroAI.cpp \
	src/systems/Combat.cpp \
	src/systems/TimeHistory.cpp \
	src/core/Profile.cpp \
	src/core/Simulation.cpp \
	src/core/Session.cpp

BUILD_DIR := build-headless
CORE_OBJS := $(patsubst src/%.cpp,$(BUILD_DIR)/obj/%.o,$(CORE_SRCS))

.PHONY: all test clean

all: $(BUILD_DIR)/test_simulation $(BUILD_DIR)/test_time $(BUILD_DIR)/test_session

$(BUILD_DIR)/obj/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/test_simulation: tests/test_simulation.cpp $(CORE_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/test_time: tests/test_time.cpp $(CORE_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/test_session: tests/test_session.cpp $(CORE_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: all
	./$(BUILD_DIR)/test_simulation
	./$(BUILD_DIR)/test_time
	./$(BUILD_DIR)/test_session

clean:
	rm -rf $(BUILD_DIR)
