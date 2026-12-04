# Unit tests of the hardware-independent parts of src/
# Run from the project root: make test/src

# googletest installed by mise (source distribution)
GTEST_DIR := $(shell mise where github:google/googletest 2>/dev/null)
ifeq ($(GTEST_DIR),)
$(error googletest is not installed. Run "make tools/install")
endif

# Output directory
TEST_BUILD_DIR := build/test

CXXFLAGS := -std=c++17 -O0 -g -pthread
WARNINGS := -Wall -Wextra -Werror
GTEST_INCLUDES := -I$(GTEST_DIR)/googletest/include

# Sources under test
SRCS := \
	src/button/press_detector.cpp \
	src/drive/drive_logic.cpp \
	src/led/led_pattern.cpp \
	src/web/json.cpp \
	src/wifi_link/link_machine.cpp

# Test sources
TESTS := $(wildcard test/src/*_test.cpp)

OBJS := $(patsubst %.cpp,$(TEST_BUILD_DIR)/%.o,$(SRCS) $(TESTS))
GTEST_OBJS := $(TEST_BUILD_DIR)/gtest/gtest-all.o $(TEST_BUILD_DIR)/gtest/gtest_main.o
RUNNER := $(TEST_BUILD_DIR)/unit_tests

.PHONY: run
run: $(RUNNER)
	$(RUNNER)

$(RUNNER): $(OBJS) $(GTEST_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(TEST_BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(WARNINGS) $(GTEST_INCLUDES) -MMD -MP -c -o $@ $<

$(TEST_BUILD_DIR)/gtest/%.o: $(GTEST_DIR)/googletest/src/%.cc
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(GTEST_INCLUDES) -I$(GTEST_DIR)/googletest -c -o $@ $<

-include $(OBJS:.o=.d)
