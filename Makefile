CXX := clang++
CXXFLAGS := -std=c++23 -Wall -Wextra -pedantic
FRAMEWORKS := -framework OpenGL -framework GLUT

SOURCES := src/main.cc src/physics.cc src/rendering.cc src/input.cc
TARGET := src/main

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SOURCES) src/physics_engine.h
	$(CXX) $(CXXFLAGS) $(SOURCES) $(FRAMEWORKS) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)