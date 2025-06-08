#include "headers/MazeGenerator.h"
#include <cstdlib>
#include <ctime>

std::vector<std::vector<char> > createRandomMazeGrid(int seed) {
    // First define the maze using 1s and 0s (1 for wall, 0 for path)
    const int binaryMaze[9][7] = {
        {1, 1, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 1},
        {1, 0, 1, 1, 1, 0, 1},
        {1, 0, 1, 0, 0, 0, 1},
        {1, 1, 1, 0, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 1},
        {1, 0, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1}
    };

    // Convert binary maze to char maze
    std::vector<std::vector<char> > maze(9, std::vector<char>(7));
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 7; j++) {
            maze[i][j] = binaryMaze[i][j] ? 'x' : '.';
        }
    }
    
    return maze;
}
