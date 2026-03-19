# Makefile for CS3388 Assignment 4 - Link's House
# Works on macOS (Homebrew) and Linux

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -O2

# Detect macOS vs Linux
UNAME := $(shell uname)

ifeq ($(UNAME), Darwin)
    # --- macOS (Homebrew) ---
    BREW     = $(shell brew --prefix 2>/dev/null || echo /usr/local)
    INCLUDES = -I$(BREW)/include -I$(BREW)/opt/glew/include -I$(BREW)/opt/glfw/include -I$(BREW)/opt/glm/include
    LIBS     = -L$(BREW)/lib -L$(BREW)/opt/glew/lib -L$(BREW)/opt/glfw/lib \
               -lGLEW -lglfw \
               -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
else
    # --- Linux ---
    INCLUDES = $(shell pkg-config --cflags glew glfw3 2>/dev/null) -I/usr/include/glm
    LIBS     = $(shell pkg-config --libs glew glfw3 2>/dev/null) -lGL
endif

TARGET = a4
SRCS   = main.cpp PLYReader.cpp TexturedMesh.cpp BMPLoader.cpp
OBJS   = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
