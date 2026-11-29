CXX      ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra

BUILD_DIR := build
SRCS      := $(wildcard src/*.cpp)
HDRS      := $(wildcard src/*.h)
TESTS     := $(wildcard tests/*.cpp) $(wildcard tests/*.h)

.PHONY: all test demo report-data check-headers check-submission clean

all: $(BUILD_DIR)/main_debug $(BUILD_DIR)/demo

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/main_debug: $(SRCS) $(HDRS) $(TESTS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ src/*.cpp tests/*.cpp -I .

$(BUILD_DIR)/demo: $(SRCS) $(HDRS) demo/main.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -Isrc -o $@ src/*.cpp demo/main.cpp

$(BUILD_DIR)/report_data: $(SRCS) $(HDRS) tools/report_data.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -Isrc -o $@ src/*.cpp tools/report_data.cpp

test: check-headers $(BUILD_DIR)/main_debug
	./$(BUILD_DIR)/main_debug

demo: $(BUILD_DIR)/demo
	./$(BUILD_DIR)/demo

report-data: $(BUILD_DIR)/report_data
	./$(BUILD_DIR)/report_data > docs/report_data.txt

check-headers:
	@./scripts/check_headers.sh src

check-submission:
	@./scripts/check_submission.sh

clean:
	rm -rf $(BUILD_DIR) main_debug
