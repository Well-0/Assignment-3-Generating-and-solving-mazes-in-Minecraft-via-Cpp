#ifndef MAZE_READ_WRITE_UTILS_H
#define MAZE_READ_WRITE_UTILS_H

#include <iostream>
#include <vector>
#include "mcpp/mcpp.h"

// Print the maze to the console
void printMaze(const std::vector<std::vector<char>>& maze) {
    std::cout << "**Printing Maze Structure**" << std::endl;
    for (const auto& row : maze) {
        for (char cell : row) {
            std::cout << cell;
        }
        std::cout << std::endl;
    }
    std::cout << "**End Printing Maze**" << std::endl << std::endl;
}

// Read the maze from the terminal and validate input
bool readMaze(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint) {
    int xlength = 0, zlength = 0;

    std::string input;
    mcpp::MinecraftConnection mc;

    std::cout << "In Minecraft, navigate to where you need the maze" << std::endl;
    std::cout << "to be built and type - done: " << std::endl;
    std::cin >> input;
    std::cin.ignore(1000, '\n'); // Clear leftover buffer

    if (input != "done") {
        std::cout << "Invalid input! You must type 'done' exactly." << std::endl;
        return false;
    }

    basePoint = mc.getPlayerPosition() + mcpp::Coordinate(1, 0, 1);

    std::cout << "Enter the length and width of maze: " << std::endl;
    std::cin >> xlength >> zlength;

    if (std::cin.fail() || xlength <= 0 || zlength <= 0) {
        std::cout << "Length and width arguments are not correct!" << std::endl;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return false;
    }

    if (xlength % 2 == 0 || zlength % 2 == 0) {
        std::cout << "Length and width should be odd numbers!" << std::endl;
        return false;
    }

    std::cout << "Enter the maze structure: " << std::endl;
    maze.resize(zlength);
    int charsRead = 0;
    char readC;

    for (int z = 0; z < zlength; ++z) {
        maze[z].resize(xlength);
        for (int x = 0; x < xlength; ++x) {
            std::cin >> readC;
            if (readC != 'x' && readC != '.') {
                std::cout << "Invalid character found in maze input." << std::endl;
                return false;
            }
            maze[z][x] = readC;
            ++charsRead;
        }
    }

    if (charsRead != xlength * zlength) {
        std::cout << "Structure not correct - only read " << charsRead
                  << " characters instead of " << xlength * zlength << std::endl;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return false;
    }

    return true;
}

// Build the maze in Minecraft
void buildMazeInMinecraft(const std::vector<std::vector<char>>& maze, const mcpp::Coordinate& basePoint) {
    mcpp::MinecraftConnection mc;
    const int wallHeight = 3;

    int width = static_cast<int>(maze[0].size());
    int length = static_cast<int>(maze.size());

    for (int z = 0; z < length; ++z) {
        for (int x = 0; x < width; ++x) {
            if (maze[z][x] == 'x') {
                for (int h = 0; h < wallHeight; ++h) {
                    mc.setBlock(basePoint + mcpp::Coordinate(x, h, z), mcpp::Blocks::ACACIA_WOOD_PLANK);
                }
            }
        }
    }

    int exitX = width - 2;
    int exitZ = length - 2;
    if (maze[exitZ][exitX] == '.') {
        mc.setBlock(basePoint + mcpp::Coordinate(exitX, 0, exitZ), mcpp::Blocks::BLUE_CARPET);
    }
}

#endif // MAZE_READ_WRITE_UTILS_H
