.default: all

all: build_dir mazeRunner

build_dir:
	mkdir -p build

clean:
	rm -rf build

mazeRunner: build/mazeRunner.o build/mazeSolver.o build/menuUtils.o build/MazeReadWriteUtils.o build/MazeGenerator.o
	g++ -Wall -Werror -std=c++17 -g -O -o build/$@ $^ -lmcpp

build/%.o: %.cpp
	g++ -Wall -Werror -std=c++17 -g -O -c $< -o $@