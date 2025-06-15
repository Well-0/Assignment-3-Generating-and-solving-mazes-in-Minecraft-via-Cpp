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

/* Gets the player's current position in Minecraft and sets it as the maze's starting point.
   The user must move to the spot in-game and type "done" to confirm. */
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


// Prompt user for maze dimensions.
// Must be positive and odd numbers only, otherwise it’s invalid.
// Asks user for maze dimensions and validates them (must be odd and > 0)
bool readLengthWidth(int& numRows, int& numCols) {
    bool valid = false;

    std::cout << "Enter the length and width of the maze (both odd and greater than 0): " << std::endl;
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

// Validates the maze for a single entrance and full reachability
bool validateMaze(const std::vector<std::vector<char>>& maze) {
    int rows = maze.size();
    int cols = maze[0].size();
    int entranceCount = 0;
    int entranceRow = -1;
    int entranceCol = -1;

    // Check borders for entrance
    for (int i = 0; i < rows; ++i) {
        if (maze[i][0] == PATH_CHAR) {
            entranceRow = i;
            entranceCol = 0;
            entranceCount++;
        }
        if (maze[i][cols - 1] == PATH_CHAR) {
            entranceRow = i;
            entranceCol = cols - 1;
            entranceCount++;
        }
    }
    for (int j = 1; j < cols - 1; ++j) {
        if (maze[0][j] == PATH_CHAR) {
            entranceRow = 0;
            entranceCol = j;
            entranceCount++;
        }
        if (maze[rows - 1][j] == PATH_CHAR) {
            entranceRow = rows - 1;
            entranceCol = j;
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
        auto [r, c] = q.front();
        q.pop();

        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                maze[nr][nc] == PATH_CHAR && !visited[nr][nc]) {
                visited[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (maze[r][c] == PATH_CHAR && !visited[r][c]) {
                return false;
            }
        }
    }

    return true;
}

// Fix the maze if there’s no entrance.
// This will insert a valid entrance manually in case it’s missing.
void fixMaze(std::vector<std::vector<char>>& maze) {
    int rows = maze.size();
    int cols = maze[0].size();

    for (int i = 1; i < rows - 1; ++i) {
        if (maze[i][0] == WALL_CHAR) {
            maze[i][0] = PATH_CHAR;
            return;
        }
    }

    for (int j = 1; j < cols - 1; ++j) {
        if (maze[0][j] == WALL_CHAR) {
            maze[0][j] = PATH_CHAR;
            return;
        }
    }
}

// Function to read maze structure from user input
// If invalid maze entered, gives the user chance to auto fix it.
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
    for (const auto& row : maze) {
        for (char cell : row) {
            std::cout << cell;
        }
        std::cout << std::endl;
    }
    std::cout << "**End Printing Maze**" << std::endl << std::endl;
}

/* Builds the maze in Minecraft by placing blocks for walls and paths.
   Keeps track of all changes so the maze can be undone later. */
void buildMazeInMinecraft(
    const std::vector<std::vector<char>>& maze,
    const mcpp::Coordinate& basePoint,
    ModifiedBlockArray& modifiedBlocks
) {
    mcpp::MinecraftConnection mc;
    int rows = maze.size();
    int cols = maze[0].size();

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {

            int currentY = basePoint.y - GROUND_OFFSET;

            // Flatten by stacking dirt upward until the base level is reached
            while (mc.getBlock(mcpp::Coordinate(basePoint.x + c, currentY - 1, basePoint.z + r)) == mcpp::Blocks::AIR &&
                   currentY > 1) {
                mcpp::Coordinate fillPos(basePoint.x + c, currentY - 1, basePoint.z + r);
                mcpp::BlockType old = mc.getBlock(fillPos);
                modifiedBlocks.push_back({fillPos, old});
                mc.setBlock(fillPos, mcpp::Blocks::DIRT);
                std::this_thread::sleep_for(std::chrono::milliseconds(DELAY_MS));
                currentY--;
            }

            mcpp::Coordinate ground(basePoint.x + c, currentY, basePoint.z + r);
            mcpp::BlockType oldGround = mc.getBlock(ground);
            modifiedBlocks.push_back({ground, oldGround});
            mc.setBlock(ground, mcpp::Blocks::GRASS);
            std::this_thread::sleep_for(std::chrono::milliseconds(DELAY_MS));

            // Place path or wall blocks
            if (maze[r][c] == WALL_CHAR) {
                for (int h = 0; h < WALL_HEIGHT; ++h) {
                    mcpp::Coordinate pos(basePoint.x + c, currentY + 1 + h, basePoint.z + r);
                    mcpp::BlockType original = mc.getBlock(pos);
                    modifiedBlocks.push_back({pos, original});
                    mc.setBlock(pos, mcpp::Blocks::ACACIA_WOOD_PLANK);
                    std::this_thread::sleep_for(std::chrono::milliseconds(DELAY_MS));
                }
            }
        }
    }

    // Find entrance and exit on maze border
    int entranceRow = -1, entranceCol = -1;
    int exitRow = -1, exitCol = -1;

    for (int i = 0; i < rows; ++i) {
        if (maze[i][0] == PATH_CHAR && entranceRow == -1) {
            entranceRow = i; entranceCol = 0;
        } else if (maze[i][cols - 1] == PATH_CHAR) {
            exitRow = i; exitCol = cols - 1;
        }
    }
    for (int j = 0; j < cols; ++j) {
        if (maze[0][j] == PATH_CHAR && entranceRow == -1) {
            entranceRow = 0; entranceCol = j;
        } else if (maze[rows - 1][j] == PATH_CHAR) {
            exitRow = rows - 1; exitCol = j;
        }
    }

    if (entranceRow == exitRow && entranceCol == exitCol) {
        for (int r = rows - 1; r >= 0; --r) {
            for (int c = cols - 1; c >= 0; --c) {
                if ((r == 0 || r == rows - 1 || c == 0 || c == cols - 1) &&
                    maze[r][c] == PATH_CHAR &&
                    !(r == entranceRow && c == entranceCol)) {
                    exitRow = r; exitCol = c;
                    break;
                }
            }
            if (exitRow != -1) break;
        }
    }

    if (entranceRow != -1 && entranceCol != -1) {
        mcpp::Coordinate entrancePos(basePoint.x + entranceCol, basePoint.y, basePoint.z + entranceRow);
        mcpp::BlockType oldEntrance = mc.getBlock(entrancePos);
        modifiedBlocks.push_back({entrancePos, oldEntrance});
        mc.setBlock(entrancePos, mcpp::Blocks::BLUE_CARPET);
        std::this_thread::sleep_for(std::chrono::milliseconds(DELAY_MS));
    }

    if (exitRow != -1 && exitCol != -1) {
        mcpp::Coordinate exitPos(basePoint.x + exitCol, basePoint.y, basePoint.z + exitRow);
        mcpp::BlockType oldExit = mc.getBlock(exitPos);
        modifiedBlocks.push_back({exitPos, oldExit});
        mc.setBlock(exitPos, mcpp::Blocks::RED_CARPET);
        std::this_thread::sleep_for(std::chrono::milliseconds(DELAY_MS));
    }
}
/* Clears the entire maze from the Minecraft world by restoring all blocks
 recorded during the build process. This enables the undo functionality and
 prevents permanent modifications to the player’s world.*/

void clearMazeInMinecraft(ModifiedBlockArray& modifiedBlocks) {
    mcpp::MinecraftConnection mc;

    for (int i = 0; i < modifiedBlocks.getSize(); ++i) {
        mc.setBlock(modifiedBlocks[i].pos, modifiedBlocks[i].original);
    }

    modifiedBlocks.clear();
    std::cout << "Minecraft maze cleared." << std::endl;
}


