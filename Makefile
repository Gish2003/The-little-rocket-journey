# The Little Rocket's Journey — build file (MinGW-w64 g++).
#
# freeglut headers/libs are provided by the MinGW64 toolchain, so no -Iinclude
# / -Llib is required here. If you ship freeglut locally, add: -Iinclude -Llib.

CXX      := g++
CXXFLAGS := -std=c++17 -O2
SRC      := $(wildcard src/*.cpp) $(wildcard src/scenes/*.cpp)
OUT      := rocket.exe

# Dynamic build (needs freeglut.dll on PATH or beside rocket.exe).
LIBS_DYN    := -lfreeglut -lopengl32 -lglu32
# Static build (no DLL needed).
LIBS_STATIC := -lfreeglut_static -lopengl32 -lglu32 -lwinmm -lgdi32

.PHONY: all static clean run frame

all: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT) $(LIBS_DYN)

static: $(SRC)
	$(CXX) $(CXXFLAGS) -DFREEGLUT_STATIC $(SRC) -o $(OUT) $(LIBS_STATIC)

run: all
	./$(OUT)

# Headless self-check: make frame T=20 OUT=out.ppm
T   ?= 20
OUT_PPM ?= out.ppm
frame: all
	./$(OUT) --frame $(T) $(OUT_PPM)

clean:
	rm -f $(OUT) *.ppm *.png
