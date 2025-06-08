#include <iostream>
#include <exception>
#include <mcpp/mcpp.h>

#include "./headers/menuUtils.h"
#include "./headers/MazeReadWriteUtils.h"
#include "./headers/mazeSolver.h"
#include "./headers/MazeGenerator.h"

#define NORMAL_MODE 0
#define TESTING_MODE 1

// Limits
#define ARG_LIMIT 2
#define MAZE_MIN_DIM 5

// Fixed testing teleport coordinates
#define TEST_COORD_X 4848
#define TEST_COORD_Y 71
#define TEST_COORD_Z 4369

enum States {
    ST_Main,
    ST_GetMaze,
    ST_SolveMaze,
    ST_Creators,
    ST_Exit
};

int main(int argc, char** argv) {
    States curState = ST_Main;
    std::vector<std::vector<char>> mazeStructure;
    mcpp::Coordinate basePoint(0, 0, 0);
    bool mazeReady = false;
    // Track modified blocks
    std::vector<ModifiedBlock> modifiedBlocks; 
    int mode = NORMAL_MODE;

    try {
        if (argc == 2) {
            std::string input(argv[1]);
            if (input == "-testmode") {
                mode = TESTING_MODE;
            } else {
                std::cout << "Enter argument `-testmode` if you need to operate in testing mode" << std::endl;
            }
        } else if (argc > ARG_LIMIT) {
            std::cout << "Can only read one command line argument, you entered more" << std::endl;
        }
    } catch (...) {
        std::cout << "Unexpected error occurred while processing arguments." << std::endl;
    }

    // Teleport player to test coordinates when in testing mode
    if (mode == TESTING_MODE) {
        try {
            mcpp::MinecraftConnection mc;
            mcpp::Coordinate testPosition(TEST_COORD_X, TEST_COORD_Y, TEST_COORD_Z);
            mc.setPlayerTilePosition(testPosition);
            std::cout << "[TESTMODE]: Player teleported to coordinates (" 
                      << testPosition.x << ", " << testPosition.y << ", " 
                      << testPosition.z << ")" << std::endl;
        } catch (std::exception& e) {
            std::cout << "[TESTMODE]: Failed to teleport player: " << e.what() << std::endl;
        }
    }

    printStartText();
    bool exitFlag = false;

    while (!exitFlag) {
        if (curState == ST_Main) {
            printMainMenu();
            int menuItem = 0;
            std::cin >> menuItem;

            if (menuItem == 1) {
                curState = ST_GetMaze;
            } else if (menuItem == 2) {
                if (mazeReady) {
                    buildMazeInMinecraft(mazeStructure, basePoint, modifiedBlocks);
                    std::cout << "Maze built successfully in Minecraft." << std::endl;
                } else {
                    std::cout << "You must first read or generate a maze before building it." << std::endl;
                }
            } else if (menuItem == 3) {
                curState = ST_SolveMaze;
            } else if (menuItem == 4) {
                curState = ST_Creators;
            } else if (menuItem == 5) {
                if (mazeReady) {
                    clearMazeInMinecraft(modifiedBlocks);
                }
                curState = ST_Exit;
                exitFlag = true;
            } else {
                std::cout << "Input Error: Enter a number between 1 and 5 ...." << std::endl;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
            }

        } else if (curState == ST_GetMaze) {
            printGenerateMazeMenu();
            int menuItem = 0;
            std::cin >> menuItem;

            if (menuItem == 1) {
                bool success = readMaze(mazeStructure, basePoint);
                if (success) {
                    std::cout << "Maze read successfully" << std::endl;
                    printMaze(mazeStructure);
                    mazeReady = true;
                    curState = ST_Main;
                } else {
                    std::cout << "Error Reading Maze. Try again." << std::endl;
                }
            } else if (menuItem == 2) {
                // Set the base point using ReadBasePoint
                // TODO: one thing to note is that the error handling likely
                // wont work as expected becasue we need to reprint the menu and
                // listen for input again.
                if (!ReadBasePoint(basePoint)) {
                    std::cout << "Failed to set base point. Try again." << std::endl;
                } else {
                    int width = 0, height = 0;
                    std::cout << "Enter the length and width of maze:" << std::endl;
                    std::cin >> width >> height;

                    if (width < MAZE_MIN_DIM || height < MAZE_MIN_DIM) {
                        std::cout << "Maze dimensions must be at least 5x5. Try again." << std::endl;
                    } else {
                        mazeStructure = createRandomMazeGrid(width, height, mode);
                        mazeReady = true;
                        std::cout << "Generated new maze:" << std::endl;
                        printMaze(mazeStructure);
                        curState = ST_Main;
                    }
                }
            } else if (menuItem == 3) {
                curState = ST_Main;
            } else {
                std::cout << "Input Error: Enter a number between 1 and 3 ...." << std::endl;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
            }

        } else if (curState == ST_SolveMaze) {
            printSolveMazeMenu();
            int menuItem = 0;
            std::cin >> menuItem;

            if (menuItem == 1 || menuItem == 2) {
                if (mazeReady) {
                    if (menuItem == 1) {
                        manualSolveMaze(mazeStructure, basePoint);
                        std::cout << "Manual solving mode activated." << std::endl;
                    } else {
                        std::cout << "TODO: Not implemented yet." << std::endl;
                        /*
                        std::vector<std::vector<char>> solution;
                        bool solved = solveMaze(mazeStructure, solution);
                        if (solved) {
                            std::cout << "Maze solved successfully!" << std::endl;
                            printMaze(solution);
                        } else {
                            std::cout << "The maze is unsolvable." << std::endl;
                        }
                        */
                    }
                } else {
                    std::cout << "You must first read or generate a maze before solving it." << std::endl;
                }
            } else if (menuItem == 3) {
                curState = ST_Main;
            } else {
                std::cout << "Error: input a valid number between 1 and 3...." << std::endl;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
            }

        } else if (curState == ST_Creators) {
            printTeamInfo();
            curState = ST_Main;
        }
    }

    printExitMassage();
    return 0;
}


