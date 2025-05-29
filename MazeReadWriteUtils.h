#ifndef MAZE_READ_WRITE_UTILS_H
#define MAZE_READ_WRITE_UTILS_H

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "mcpp/mcpp.h"

// Prompts the player to type "done" and sets basePoint
bool ReadBasePoint(mcpp::Coordinate& start) {
    std::string input = "";
    bool success = true;
    mcpp::MinecraftConnection mc;

    std::cout << "In Minecraft, navigate to where you need the maze" << std::endl;
    std::cout << "to be built and type - done: " << std::endl;

    std::cin >> input;
    if (std::cin.fail()) {
        success = false;
    }

    if (success) {
        start = mc.getPlayerPosition() + mcpp::Coordinate(1, 0, 1);
    } else {
        std::cout << "Basepoint is not correct." << std::endl;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
    }

    return success;
}

// Reads and validates maze dimensions
bool readLengthWidth(int& xlength, int& zlength) {
    bool success = true;

    std::cout << "Enter the length and width of maze: " << std::endl;
    std::cin >> xlength >> zlength;

    if (xlength <= 0 || zlength <= 0 || xlength % 2 == 0 || zlength % 2 == 0) {
        success = false;
        std::cout << "Length and width must be positive odd numbers!" << std::endl;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
    }

    return success;
}

<<<<<<< Updated upstream
// Reads maze layout from terminal
bool readMaze(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint) {
    int xlength = 0;
    int zlength = 0;
=======
// Recursive Division Algorithm
void divideMaze(std::vector<std::vector<char>>& maze, int xStart, int zStart, int width, int height) {
    if (width <= 2 || height <= 2) return;
>>>>>>> Stashed changes

    bool horizontal = (width < height) ? true : (width > height ? false : rand() % 2);
    if (horizontal) {
        int wallZ = zStart + 1 + rand() % ((height - 2) / 2) * 2;
        int passageX = xStart + (rand() % ((width - 1) / 2)) * 2 + 1;
        for (int x = xStart; x < xStart + width; x++) maze[wallZ][x] = 'x';
        maze[wallZ][passageX] = '.';

        divideMaze(maze, xStart, zStart, width, wallZ - zStart);
        divideMaze(maze, xStart, wallZ + 1, width, zStart + height - wallZ - 1);
    } else {
        int wallX = xStart + 1 + rand() % ((width - 2) / 2) * 2;
        int passageZ = zStart + (rand() % ((height - 1) / 2)) * 2 + 1;
        for (int z = zStart; z < zStart + height; z++) maze[z][wallX] = 'x';
        maze[passageZ][wallX] = '.';

        divideMaze(maze, xStart, zStart, wallX - xStart, height);
        divideMaze(maze, wallX + 1, zStart, xStart + width - wallX - 1, height);
    }
}

void generateMaze(std::vector<std::vector<char>>& maze, int xlength, int zlength) {
    maze.resize(zlength, std::vector<char>(xlength, 'x'));
    for (int z = 1; z < zlength; z += 2)
        for (int x = 1; x < xlength; x += 2)
            maze[z][x] = '.';

    srand(static_cast<unsigned>(time(nullptr)));
    divideMaze(maze, 1, 1, xlength - 2, zlength - 2);
}

// Prints the maze to the terminal
void printMaze(const std::vector<std::vector<char>>& maze) {
    std::cout << "**Printing Maze Structure**" << std::endl;
    for (int z = 0; z < static_cast<int>(maze.size()); z++) {
        for (int x = 0; x < static_cast<int>(maze[0].size()); x++) {
            std::cout << maze[z][x];
        }
        std::cout << std::endl;
    }
    std::cout << "**End Printing Maze**" << std::endl << std::endl;
}

// Builds the maze in Minecraft using ACACIA_WOOD_PLANK and BLUE_CARPET
void buildMazeInMinecraft(const std::vector<std::vector<char>>& maze, const mcpp::Coordinate& basePoint) {
    mcpp::MinecraftConnection mc;
    const int wallHeight = 3;

    int width = static_cast<int>(maze[0].size());
    int length = static_cast<int>(maze.size());

    // Build maze walls
    for (int z = 0; z < length; z++) {
        for (int x = 0; x < width; x++) {
            if (maze[z][x] == 'x') {
                for (int h = 0; h < wallHeight; h++) {
                    mcpp::Coordinate pos(basePoint.x + x, basePoint.y + h, basePoint.z + z);
                    mc.setBlock(pos, mcpp::Blocks::ACACIA_WOOD_PLANK);
                }
            }
        }
    }

    // Mark the exit with BLUE_CARPET
    int exitX = width - 2;
    int exitZ = length - 2;2
    if (maze[exitZ][exitX] == '.') {
        mcpp::Coordinate exitPos(basePoint.x + exitX, basePoint.y, basePoint.z + exitZ);
        mc.setBlock(exitPos, mcpp::Blocks::BLUE_CARPET);
    }
}

#endif


