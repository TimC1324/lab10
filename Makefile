# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Program name (without .exe)
PROGRAMS = string_calc

# Source file
SRC = string_calc.cpp

# Default rule: build the program
$(PROGRAMS): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(PROGRAMS) $(SRC)

# Cross-platform clean rule
clean:
ifeq ($(OS),Windows_NT)
	del /Q $(PROGRAMS).exe
else
	rm -f $(PROGRAMS)
endif
