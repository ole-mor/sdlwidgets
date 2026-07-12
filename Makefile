# --- CMake Wrapper Makefile ---

# Default target: builds the project
all:
	@cmake -B build -S .
	@cmake --build build
	@./build/sdl_experiment

build:
	@cmake -B build -S .
	@cmake --build build

# Quick run (builds first, then runs)
run: build
	@./build/sdl_experiment

# Clean build artifacts
clean:
	@rm -rf build

.PHONY: all build run clean
