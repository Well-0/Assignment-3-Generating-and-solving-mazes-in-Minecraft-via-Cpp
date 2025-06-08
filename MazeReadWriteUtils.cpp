#include "./headers/MazeReadWriteUtils.h"
#include "mcpp/mcpp.h"
#include <iostream>
#include <thread> 
#include <chrono> 
#include <queue>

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

// Validates the maze 
bool validateMaze(const std::vector<std::vector<char>>& maze) {
    int rows = maze.size();
    int cols = maze[0].size();
    int entranceCount = 0;
    std::pair<int, int> entrance;

    for (int i = 0; i < rows; ++i) {
        if (maze[i][0] == '.') { entranceCount++; entrance = {i, 0}; }
        if (maze[i][cols - 1] == '.') { entranceCount++; entrance = {i, cols - 1}; }
    }
    for (int j = 1; j < cols - 1; ++j) {
        if (maze[0][j] == '.') { entranceCount++; entrance = {0, j}; }
        if (maze[rows - 1][j] == '.') { entranceCount++; entrance = {rows - 1, j}; }
    }

    if (entranceCount != 1) return false;

    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::queue<std::pair<int, int>> q;
    q.push(entrance);
    visited[entrance.first][entrance.second] = true;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto current = q.front(); q.pop();
        int r = current.first;
        int c = current.second;

        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                maze[nr][nc] == '.' && !visited[nr][nc]) {
                visited[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (maze[r][c] == '.' && !visited[r][c]) return false;
        }
    }

    return true;
}

// Fix minimal entrance issue (auto-fix)
void fixMaze(std::vector<std::vector<char>>& maze) {
    int rows = maze.size();
    int cols = maze[0].size();

    for (int i = 1; i < rows - 1; ++i) {
        if (maze[i][0] == '.') return;
        if (maze[i][0] == 'x') {
            maze[i][0] = '.';
            return;
        }
    }
    for (int j = 1; j < cols - 1; ++j) {
        if (maze[0][j] == '.') return;
        if (maze[0][j] == 'x') {
            maze[0][j] = '.';
            return;
        }
    }
}

// Function to read maze structure from user input
bool readMaze(std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint) {
    int rows = 0, cols = 0;

    if (!ReadBasePoint(basePoint)) return false;
    if (!readLengthWidth(rows, cols)) return false;

    std::cout << "Enter the maze structure (" << rows << " rows of " << cols << " characters):" << std::endl;

    maze.resize(rows);
    char readC;
    int charsRead = 0;

    // Read each character and build the 2D maze structure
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

    if (!validateMaze(maze)) {
        char response;
        std::cout << "Errors detected. Would you like to automatically fix them? (y/n) ";
        std::cin >> response;

        if (response == 'y' || response == 'Y') {
            fixMaze(maze);
        } else {
            std::cout << "Errors detected. Please try again." << std::endl;
            return false;
        }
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

//Builds maze using the ACACIA WOOD PLANKS
void buildMazeInMinecraft(const std::vector<std::vector<char>>& maze, const mcpp::Coordinate& basePoint, std::vector<ModifiedBlock>& modifiedBlocks) {
    mcpp::MinecraftConnection mc;
    const int wallHeight = 3;

    int rows = static_cast<int>(maze.size());
    int cols = static_cast<int>(maze[0].size());

    // Flatten ground to avoid floating blocks
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            mcpp::Coordinate ground(basePoint.x + c, basePoint.y - 1, basePoint.z + r);
            mcpp::BlockType oldGround = mc.getBlock(ground);
            modifiedBlocks.push_back({ground, oldGround});
            mc.setBlock(ground, mcpp::Blocks::GRASS);
            std::this_thread::sleep_for(std::chrono::milliseconds(50)); 
            
            if (maze[r][c] == 'x') {
                for (int h = 0; h < wallHeight; ++h) {
                    mcpp::Coordinate pos(basePoint.x + c, basePoint.y + h, basePoint.z + r);
                    mcpp::BlockType original = mc.getBlock(pos);
                    modifiedBlocks.push_back({pos, original});
                    mc.setBlock(pos, mcpp::Blocks::ACACIA_WOOD_PLANK);
                    std::this_thread::sleep_for(std::chrono::milliseconds(50)); 
                }
            }
        }
    }

    // Marks the exit of the maze, places the blue carpet down
    int exitRow = rows - 2;
    int exitCol = cols - 2;
    if (maze[exitRow][exitCol] == '.') {
        mcpp::Coordinate exitPos(basePoint.x + exitCol, basePoint.y, basePoint.z + exitRow);
        mcpp::BlockType oldExit = mc.getBlock(exitPos);
        modifiedBlocks.push_back({exitPos, oldExit});
        mc.setBlock(exitPos, mcpp::Blocks::BLUE_CARPET);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

//Clears the built maze
void clearMazeInMinecraft(std::vector<ModifiedBlock>& modifiedBlocks) {
    mcpp::MinecraftConnection mc;

    for (const ModifiedBlock& block : modifiedBlocks) {
        mc.setBlock(block.pos, block.original);
    }

    modifiedBlocks.clear();
    std::cout << "Minecraft maze cleared." << std::endl;
}
