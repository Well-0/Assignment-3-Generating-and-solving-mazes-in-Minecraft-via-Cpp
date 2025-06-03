#ifndef MAZE_READ_WRITE_UTILS_H
#define MAZE_READ_WRITE_UTILS_H

#include <iostream>
#include <vector>
#include "mcpp/mcpp.h"

// Prompt the user to type "done" in Minecraft, sets the basePoint to player pos + (1,0,1)
bool ReadBasePoint(mcpp::Coordinate& start) {
    std::string input;
    mcpp::MinecraftConnection mc;

    std::cout << "In Minecraft, navigate to where you need the maze" << std::endl;
    std::cout << "to be built and type - done: " << std::endl;

    std::cin >> input;

    if (input != "done") {
        std::cout << "Invalid input! You must type 'done' exactly." << std::endl;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return false;
    }

    start = mc.getPlayerPosition() + mcpp::Coordinate(1, 0, 1);
    return true;
}

// Ask the user for maze dimensions and ensure they are valid odd numbers
bool readLengthWidth(int& xlength, int& zlength) {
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

    return true;
}

// Read the maze layout character-by-character
bool readMaze(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint) {
    int xlength = 0, zlength = 0;

    if (!ReadBasePoint(basePoint)) return false;
    if (!readLengthWidth(xlength, zlength)) return false;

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
#ifndef MAZE_READ_WRITE_UTILS_H
#define MAZE_READ_WRITE_UTILS_H

#include <iostream>
#include <vector>
#include "mcpp/mcpp.h"

// Prompt the user to type "done" in Minecraft, sets the basePoint to player pos + (1,0,1)
bool ReadBasePoint(mcpp::Coordinate& start) {
    std::string input;
    mcpp::MinecraftConnection mc;

    std::cout << "In Minecraft, navigate to where you need the maze" << std::endl;
    std::cout << "to be built and type - done: " << std::endl;

    std::cin >> input;

    if (input != "done") {
        std::cout << "Invalid input! You must type 'done' exactly." << std::endl;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return false;
    }

    start = mc.getPlayerPosition() + mcpp::Coordinate(1, 0, 1);
    return true;
}

// Ask the user for maze dimensions and ensure they are valid odd numbers
bool readLengthWidth(int& xlength, int& zlength) {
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

    return true;
}

// Read the maze layout character-by-character
bool readMaze(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint) {
    int xlength = 0, zlength = 0;

    if (!ReadBasePoint(basePoint)) return false;
    if (!readLengthWidth(xlength, zlength)) return false;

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

    // Mark the exit
    int exitX = width - 2;
    int exitZ = length - 2;
    if (maze[exitZ][exitX] == '.') {
        mc.setBlock(basePoint + mcpp::Coordinate(exitX, 0, exitZ), mcpp::Blocks::BLUE_CARPET);
    }
}

#endif // MAZE_READ_WRITE_UTILS_H
