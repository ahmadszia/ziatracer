CXX := g++
CXXFLAGS := -O2 -std=c++17 -Wall -Wextra

.PHONY: all interactive

all: main interactive

main: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o main

interactive: interactive.cpp camera.h
	$(CXX) $(CXXFLAGS) interactive.cpp -o interactive -lX11
