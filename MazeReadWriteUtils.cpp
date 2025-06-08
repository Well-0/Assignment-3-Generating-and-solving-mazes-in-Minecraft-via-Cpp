#include "./headers/MazeReadWriteUtils.h"
#include "mcpp/mcpp.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <queue>

// Constants
#define GROUND_OFFSET 1
#define MAX_IGNORE_CHARS 1000
#define WALL_CHAR 'x'
#define PATH_CHAR '.'
#define WALL_HEIGHT 3
#define DELAY_MS 50

// Reads the player's position in Minecraft and sets the base point for maze construction
bool ReadBasePoint(mcpp::Coordinate& start) {
    std::string input;
    mcpp::MinecraftConnection mc;
    bool success = false;

    std::cout << "In Minecraft, navigate to where you need the maze\n"
              << "to be built and type - done: " << std::endl;
    std::cin >> input;

    if (input == "done") {
        start = mc.getPlayerPosition() + mcpp::Coordinate(1, 0, 1);
        success = true;
    } else {
        std::cout << "Invalid input! You must type 'done' exactly." << std::endl;
        std::cin.clear();
        std::cin.ignore(MAX_IGNORE_CHARS, '\n');
    }

    return success;
}

// Asks user for maze dimensions and validates them (must be odd and > 0)
bool readLengthWidth(int& numRows, int& numCols) {
    bool valid = false;

    std::cout << "Enter the length and width of the maze (both odd): " << std::endl;
    std::cin >> numRows >> numCols;

    if (!std::cin.fail() && numRows > 0 && numCols > 0) {
        if (numRows % 2 == 1 && numCols % 2 == 1) {
            valid = true;
        } else {
            std::cout << "Length and width should be odd numbers!" << std::endl;
        }
    } else {
        std::cout << "Length and width arguments are not correct!" << std::endl;
        std::cin.clear();
        std::cin.ignore(MAX_IGNORE_CHARS, '\n');
    }

    return valid;
}

// Validates the maze for a single entrance 
bool validateMaze(const std::vector<std::vector<char>>& maze) {
    size_t rows = maze.size();
    size_t cols = maze[0].size();
    int entranceCount = 0;
    int entranceRow = -1;
    int entranceCol = -1;

    // Check borders for entrance; makes sure maze is correct
    for (size_t i = 0; i < rows; ++i) {
        if (maze[i][0] == PATH_CHAR) {
            entranceRow = static_cast<int>(i);
            entranceCol = 0;
            entranceCount++;
        }
        if (maze[i][cols - 1] == PATH_CHAR) {
            entranceRow = static_cast<int>(i);
            entranceCol = static_cast<int>(cols - 1);
            entranceCount++;
        }
    }
    for (size_t j = 1; j < cols - 1; ++j) {
        if (maze[0][j] == PATH_CHAR) {
            entranceRow = 0;
            entranceCol = static_cast<int>(j);
            entranceCount++;
        }
        if (maze[rows - 1][j] == PATH_CHAR) {
            entranceRow = static_cast<int>(rows - 1);
            entranceCol = static_cast<int>(j);
            entranceCount++;
        }
    }

    if (entranceCount != 1) {
        return false;
    }

    // BFS to check reachability
    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::queue<std::pair<int, int>> q;

    q.push({entranceRow, entranceCol});
    visited[entranceRow][entranceCol] = true;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!q.empty()) {
        std::pair<int, int> current = q.front();
        q.pop();
        int r = current.first;
        int c = current.second;

        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (nr >= 0 && static_cast<size_t>(nr) < rows &&
                nc >= 0 && static_cast<size_t>(nc) < cols &&
                maze[nr][nc] == PATH_CHAR && !visited[nr][nc]) {
                visited[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }

    for (size_t r = 0; r < rows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            if (maze[r][c] == PATH_CHAR && !visited[r][c]) {
                return false;
            }
        }
    }

    return true;
}

// Fix entrance issue by inserting a valid entrance
void fixMaze(std::vector<std::vector<char>>& maze) {
    size_t rows = maze.size();
    size_t cols = maze[0].size();

    for (size_t i = 1; i < rows - 1; ++i) {
        if (maze[i][0] == WALL_CHAR) {
            maze[i][0] = PATH_CHAR;
            return;
        }
    }

    for (size_t j = 1; j < cols - 1; ++j) {
        if (maze[0][j] == WALL_CHAR) {
            maze[0][j] = PATH_CHAR;
            return;
        }
    }
}

// Function to read maze structure from the user input
bool readMaze(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint) {
    int rows = 0, cols = 0;
    bool result = false;

    if (ReadBasePoint(basePoint) && readLengthWidth(rows, cols)) {
        maze.resize(rows);
        int charsRead = 0;
        char ch;

        std::cout << "Enter the maze structure (" << rows << " rows of " << cols << " characters):" << std::endl;

        for (int i = 0; i < rows; ++i) {
            maze[i].resize(cols);
            for (int j = 0; j < cols; ++j) {
                std::cin >> ch;
                if (ch != WALL_CHAR && ch != PATH_CHAR) {
                    std::cout << "Invalid character found in maze input." << std::endl;
                    return false;
                }
                maze[i][j] = ch;
                charsRead++;
            }
        }

        if (charsRead != rows * cols) {
            std::cout << "Structure not correct - only read " << charsRead
                      << " characters instead of " << rows * cols << std::endl;
        } else {
            if (!validateMaze(maze)) {
                char choice;
                std::cout << "Errors detected. Would you like to automatically fix them? (y/n) ";
                std::cin >> choice;

                if (choice == 'y' || choice == 'Y') {
                    fixMaze(maze);
                    result = true;
                } else {
                    std::cout << "Errors detected. Please try again." << std::endl;
                }
            } else {
                result = true;
            }
        }
    }

    return result;
}

// Prints the maze to terminal
void printMaze(const std::vector<std::vector<char>>& maze) {
    std::cout << "**Printing Maze Structure**" << std::endl;
    for (size_t i = 0; i < maze.size(); ++i) {
        for (size_t j = 0; j < maze[i].size(); ++j) {
            std::cout << maze[i][j];
        }
        std::cout << std::endl;
    }
    std::cout << "**End Printing Maze**" << std::endl << std::endl;
}

// Builds maze in Minecraft using Acacia Planks and Blue Carpet
void buildMazeInMinecraft(const std::vector<std::vector<char>>& maze,
                          const mcpp::Coordinate& basePoint,
                          std::vector<ModifiedBlock>& modifiedBlocks) {
    mcpp::MinecraftConnection mc;
    size_t rows = maze.size();
    size_t cols = maze[0].size();

    for (size_t r = 0; r < rows; ++r) {
        for (size_t c = 0; c < cols; ++c) {
            mcpp::Coordinate ground(basePoint.x + static_cast<int>(c),
                                    basePoint.y - GROUND_OFFSET,
                                    basePoint.z + static_cast<int>(r));
            mcpp::BlockType oldGround = mc.getBlock(ground);
            modifiedBlocks.push_back({ground, oldGround});
            mc.setBlock(ground, mcpp::Blocks::GRASS);
            std::this_thread::sleep_for(std::chrono::milliseconds(DELAY_MS));

            if (maze[r][c] == WALL_CHAR) {
                for (int h = 0; h < WALL_HEIGHT; ++h) {
                    mcpp::Coordinate pos(basePoint.x + static_cast<int>(c),
                                         basePoint.y + h,
                                         basePoint.z + static_cast<int>(r));
                    mcpp::BlockType original = mc.getBlock(pos);
                    modifiedBlocks.push_back({pos, original});
                    mc.setBlock(pos, mcpp::Blocks::ACACIA_WOOD_PLANK);
                    std::this_thread::sleep_for(std::chrono::milliseconds(DELAY_MS));
                }
            }
        }
    }

    // Place exit marker
    int exitRow = static_cast<int>(rows - 2);
    int exitCol = static_cast<int>(cols - 2);
    if (maze[exitRow][exitCol] == PATH_CHAR) {
        mcpp::Coordinate exitPos(basePoint.x + exitCol,
                                 basePoint.y,
                                 basePoint.z + exitRow);
        mcpp::BlockType oldExit = mc.getBlock(exitPos);
        modifiedBlocks.push_back({exitPos, oldExit});
        mc.setBlock(exitPos, mcpp::Blocks::BLUE_CARPET);
        std::this_thread::sleep_for(std::chrono::milliseconds(DELAY_MS));
    }
}

// Clears the built maze by restoring all changed blocks
void clearMazeInMinecraft(std::vector<ModifiedBlock>& modifiedBlocks) {
    mcpp::MinecraftConnection mc;

    for (size_t i = 0; i < modifiedBlocks.size(); ++i) {
        mc.setBlock(modifiedBlocks[i].pos, modifiedBlocks[i].original);
    }

    modifiedBlocks.clear();
    std::cout << "Minecraft maze cleared." << std::endl;
}


