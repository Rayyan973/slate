CXXFLAGS ?= -std=c++17 -O2 -Wall -Wpedantic
BUILD := build
CORE := src/framebuffer.cpp src/mat4.cpp src/rasterizer.cpp
HEADERS := $(wildcard src/*.h)

$(BUILD)/slate: src/main.cpp $(CORE) $(HEADERS) | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/main.cpp $(CORE) $(LDFLAGS) -o $@

$(BUILD)/test: tests/test.cpp $(CORE) $(HEADERS) | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -Isrc tests/test.cpp $(CORE) $(LDFLAGS) -o $@

$(BUILD):
	mkdir -p $@

.PHONY: test
test: $(BUILD)/test $(BUILD)/slate
	$(BUILD)/test
	python3 tests/cli.py $(BUILD)/slate
