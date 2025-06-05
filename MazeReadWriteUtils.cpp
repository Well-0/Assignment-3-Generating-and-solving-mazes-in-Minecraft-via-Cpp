#include "./headers/MazeReadWriteUtils.h"
#include <iostream>

bool ReadBasePoint(mcpp::Coordinate& start) {
    std::string input;
    mcpp::MinecraftConnection mc;

    std::cout << "In Minecraft, navigate to where you need the maze\n"
              << "to be built and type - done: " << std::endl;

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

bool readLengthWidth(int& numRows, int& numCols) {
    std::cout << "Enter the lenght and width of the maze (both odd): " << std::endl;

    std::cin >> numRows >> numCols;

    if (std::cin.fail() || numRows <= 0 || numCols <= 0) {
        std::cout << "Length and width arguments are not correct!" << std::endl;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return false;
    }

    if (numRows % 2 == 0 || numCols % 2 == 0) {
        std::cout << "Length and width should be odd numbers!" << std::endl;
        return false;
    }

    return true;
}

bool readMaze(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint) {
    int rows = 0, cols = 0;

    if (!ReadBasePoint(basePoint)) return false;
    if (!readLengthWidth(rows, cols)) return false;

    std::cout << "Enter the maze structure (" << rows << " rows of " << cols << " characters):" << std::endl;

    maze.resize(rows);
    char readC;
    int charsRead = 0;

    for (int r = 0; r < rows; ++r) {
        maze[r].resize(cols);
        for (int c = 0; c < cols; ++c) {
            std::cin >> readC;
            if (readC != 'x' && readC != '.') {
                std::cout << "Invalid character found in maze input." << std::endl;
                return false;
            }
            maze[r][c] = readC;
            ++charsRead;
        }
    }

    if (charsRead != rows * cols) {
        std::cout << "Structure not correct - only read " << charsRead
                  << " characters instead of " << rows * cols << std::endl;
        return false;
    }

    return true;
}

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

void buildMazeInMinecraft(const std::vector<std::vector<char>>& maze, const mcpp::Coordinate& basePoint) {
    mcpp::MinecraftConnection mc;
    const int wallHeight = 3;

    int rows = static_cast<int>(maze.size());
    int cols = static_cast<int>(maze[0].size());

    // Flatten ground to avoid floating blocks
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            mcpp::Coordinate ground(basePoint.x + c, basePoint.y - 1, basePoint.z + r);
            mc.setBlock(ground, mcpp::Blocks::GRASS);
        }
    }

    // Build the maze walls
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (maze[r][c] == 'x') {
                for (int h = 0; h < wallHeight; ++h) {
                    mcpp::Coordinate pos(basePoint.x + c, basePoint.y + h, basePoint.z + r);
                    mc.setBlock(pos, mcpp::Blocks::ACACIA_WOOD_PLANK);
                }
            }
        }
    }

    // Mark exit
    int exitRow = rows - 2;
    int exitCol = cols - 2;
    if (maze[exitRow][exitCol] == '.') {
        mcpp::Coordinate exitPos(basePoint.x + exitCol, basePoint.y, basePoint.z + exitRow);
        mc.setBlock(exitPos, mcpp::Blocks::BLUE_CARPET);
    }
} 

//Clear Land
void clearMazeInMinecraft(const std::vector<std::vector<char>>& maze, const mcpp::Coordinate& basePoint) {
    mcpp::MinecraftConnection mc;
    const int wallHeight = 3;

    int rows = maze.size();
    int cols = maze[0].size();

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            // Clear 3-block-tall maze structure
            for (int h = 0; h < wallHeight; ++h) {
                mcpp::Coordinate pos(basePoint.x + c, basePoint.y + h, basePoint.z + r);
                mc.setBlock(pos, mcpp::Blocks::AIR);
            }

            // Restore the ground block
            mcpp::Coordinate ground(basePoint.x + c, basePoint.y - 1, basePoint.z + r);
            mc.setBlock(ground, mcpp::Blocks::GRASS);
        }
    }

    std::cout << "Minecraft maze cleared." << std::endl;
}
