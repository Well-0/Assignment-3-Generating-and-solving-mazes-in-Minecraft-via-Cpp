#ifndef MAZE_READ_WRITE_UTILS_H
#define MAZE_READ_WRITE_UTILS_H

#include <vector>
#include "mcpp/mcpp.h"

// Prompts user to type 'done' in Minecraft to set the base point
bool ReadBasePoint(mcpp::Coordinate& start);

// Read dimensions (rows and columns) for maze input
bool readLengthWidth(int& numRows, int& numCols);

// Read maze input from terminal
bool readMaze(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint);

// Print maze to terminal
void printMaze(const std::vector<std::vector<char>>& maze);

// Build the maze in Minecraft
void buildMazeInMinecraft(const std::vector<std::vector<char>>& maze, const mcpp::Coordinate& basePoint);

//Clear the maze in Minecraft
void clearMazeInMinecraft(const std::vector<std::vector<char>>& maze, const mcpp::Coordinate& basePoint);


#endif // MAZE_READ_WRITE_UTILS_H
