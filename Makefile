# Builds and runs every *Test.cpp, each linked with the other .cpp files in its folder.
#   make            build and run all tests
#   make SAN=1      same, with AddressSanitizer and UndefinedBehaviorSanitizer
#   make clean      remove build output

CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -g -O1
ifdef SAN
CXXFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
endif

BUILD := build
TEST_SOURCES := $(wildcard algorithms/*/*Test.cpp problems/*/*Test.cpp)
TEST_BINARIES := $(patsubst %.cpp,$(BUILD)/%,$(TEST_SOURCES))
PYTHON_TESTS := $(wildcard problems/*/*Test.py)

.PHONY: test clean
test: $(TEST_BINARIES)
	@set -e; for t in $(TEST_BINARIES); do ./$$t; done
	@set -e; for p in $(PYTHON_TESTS); do (cd $$(dirname $$p) && python3 -m unittest -q $$(basename $$p .py)); done

.SECONDEXPANSION:
$(BUILD)/%Test: %Test.cpp $$(filter-out %Test.cpp,$$(wildcard $$(dir $$*)*.cpp))
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -MMD -MP $^ -o $@

clean:
	rm -rf $(BUILD)

-include $(TEST_BINARIES:=.d)
