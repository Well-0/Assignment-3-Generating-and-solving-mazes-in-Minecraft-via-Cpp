#ifndef MAZE_READ_WRITE_UTILS_H
#define MAZE_READ_WRITE_UTILS_H

#include "mcpp/mcpp.h"

// Constant max blocks set
#define MAX_BLOCKS 100000

// Struct to track modified blocks in Minecraft
struct ModifiedBlock {
    mcpp::Coordinate pos;
    mcpp::BlockType original;
};

struct ModifiedBlockArray {
    ModifiedBlock blocks[MAX_BLOCKS];
    int size;
    ModifiedBlockArray() : size(0) {}
    void push_back(const ModifiedBlock& block) {
        if (size < MAX_BLOCKS) {
            blocks[size++] = block;
        }
    }
    ModifiedBlock& operator[](int index) {
        return blocks[index];
    }
    int getSize() const {
        return size;
    }
    void clear() {
        size = 0;
    }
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
void buildMazeInMinecraft(const std::vector<std::vector<char>>& maze, const mcpp::Coordinate& basePoint, ModifiedBlockArray& modifiedBlocks);

// Clear the maze in Minecraft
void clearMazeInMinecraft(ModifiedBlockArray& modifiedBlocks);

// Validate the user-defined maze
bool validateMaze(const std::vector<std::vector<char>>& maze);

// Fix an invalid maze by applying minimal corrections
void fixMaze(std::vector<std::vector<char>>& maze);

#endif // MAZE_READ_WRITE_UTILS_H
