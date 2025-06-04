#ifndef MAZE_GEN_UTILS_H
#define MAZE_GEN_UTILS_H

#include <vector>
#include <string>

// Creates a 2D vector representation of the maze
// Returns a maze where 'x' represents walls and '.' represents paths
std::vector<std::vector<char> > createRandomMazeGrid(int seed);

#endif // MAZE_GEN_UTILS_H 