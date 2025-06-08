#ifndef MAZE_READ_WRITE_UTILS_H
#define MAZE_READ_WRITE_UTILS_H

#include "mcpp/coordinate.h"
#include "mcpp/block.h"
#include <vector>

// Struct to track modified blocks in Minecraft
struct ModifiedBlock {
    mcpp::Coordinate pos;
    mcpp::BlockType original;
};

// Prompts user to type 'done' in Minecraft to set the base point
bool ReadBasePoint(mcpp::Coordinate& start);

// Read dimensions (rows and columns) for maze input
bool readLengthWidth(int& numRows, int& numCols);

// Read maze input from terminal
bool readMaze(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint);

// Print maze to terminal
void printMaze(const std::vector<std::vector<char>>& maze);

// Build the maze in Minecraft
void buildMazeInMinecraft(const std::vector<std::vector<char>>& maze, const mcpp::Coordinate& basePoint, std::vector<ModifiedBlock>& modifiedBlocks);

//Clear the maze in Minecraft
void clearMazeInMinecraft(std::vector<ModifiedBlock>& modifiedBlocks);

#endif // MAZE_READ_WRITE_UTILS_H
