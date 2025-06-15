#ifndef MAZE_GEN_UTILS_H
#define MAZE_GEN_UTILS_H

#include <vector>

// Validates if the maze dimensions are suitable for the Recursive Division algorithm
// Returns true if dimensions are valid, false otherwise
// Prints error message if invalid
bool validateMazeDimensions(int width, int height);

// Creates a 2D vector representation of the maze using Recursive Division algorithm
// It returns a maze where 'x' represents walls and '.' represents paths
// width -- width of the maze
// height -- height of the maze  
// mode -- this is the same mode defined in the main file, 0 for normal and 1 for testing
std::vector<std::vector<char> > createRandomMazeGrid(int width, int height, int mode);

#endif // MAZE_GEN_UTILS_H 