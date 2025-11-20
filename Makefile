# ============================
#   Makefile for C++ project
# ============================

# Compiler
CXX = g++
CXXFLAGS = -Wall -O2 -std=c++17

# Automatically detect all .cpp files
SRC = $(wildcard *.cpp)

# Convert .cpp → .o
OBJ = $(SRC:.cpp=.o)

# Output executable name
TARGET = mp_project

# ============================
#   Build rules
# ============================

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)

rebuild: clean all
