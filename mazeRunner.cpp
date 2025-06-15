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

// These coordinates are used in testing mode to teleport the player
// to a fixed location before building or solving the maze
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
    // Tracks the modified blocks
    ModifiedBlockArray modifiedBlocks;
    int mode = NORMAL_MODE;

    try {
        if (argc > 1) {
            if (argc > ARG_LIMIT) {
                throw std::invalid_argument("Can only read one command line argument, you entered more");
            }
            std::string input(argv[1]);
            if (input != "-testmode") {
                throw std::invalid_argument("Enter argument -testmode if you need to operate in testing mode");
            }
            // we default to normal mode unless the testmode arg has been passed, and is def valid.
            mode = TESTING_MODE;
        }
    } catch (std::invalid_argument& e) {
        std::cout << "Invalid argument: " << e.what() << std::endl;
    } catch (std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    // Teleport player to test coordinates when in testing mode
    if (mode == TESTING_MODE) {
        try {
            mcpp::MinecraftConnection mc;
            mcpp::Coordinate testPosition(TEST_COORD_X, TEST_COORD_Y, TEST_COORD_Z); 
            mc.setPlayerTilePosition(testPosition);
            // print the coordinates for sanity.
            std::cout << "[TESTMODE]: Player teleported to coordinates (" << testPosition.x << ", " << testPosition.y << ", " << testPosition.z << ")" << std::endl;
        } catch (std::exception& e) {
            // originally was gonna crash the program here but assignment docs seem
            // to suggest that fatal crashes aren't allowed, and logging is
            // better. Although I'd reasonably think that something like this
            // failing is a critical error and should crash. -- bashir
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
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << "Input Error: Enter a number between 1 and 5 ...." << std::endl;
            } else if (menuItem == 1) {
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
            bool skipMenu = false;
            printGenerateMazeMenu();
            int menuItem = 0;

            std::cin >> menuItem;
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                skipMenu = true;
            }

            if (!skipMenu) {
                if (menuItem == 1) {
                    bool success = readMaze(mazeStructure, basePoint);
                    if (success) {
                        std::cout << "Maze read successfully" << std::endl;
                        if (!validateMaze(mazeStructure)) {
                            std::cout << "Invalid maze structure." << std::endl;
                            if (mode == TESTING_MODE) {
                                curState = ST_Exit;
                                exitFlag = true;
                            }
                        } else {
                            printMaze(mazeStructure);
                            mazeReady = true;
                            curState = ST_Main;
                        }
                    } else {
                        std::cout << "Error Reading Maze. Try again." << std::endl;
                        if (mode == TESTING_MODE) {
                            curState = ST_Exit;
                            exitFlag = true;
                        } else {
                            std::cin.clear();
                            std::cin.ignore(1000, '\n');
                        }
                    }
                } else if (menuItem == 2) {
                    if (!ReadBasePoint(basePoint)) {
                        std::cout << "Failed to set base point. Try again." << std::endl;
                        if (mode == TESTING_MODE) {
                            curState = ST_Exit;
                            exitFlag = true;
                        } else {
                            curState = ST_Main;
                        }
                    } else {
                        int width = 0, height = 0;
                        std::cout << "Enter the length and width of maze:" << std::endl;
                        std::cin >> width >> height;

                        if (std::cin.fail()) {
                            std::cin.clear();
                            std::cin.ignore(1000, '\n');
                            std::cout << "Invalid input. Try again." << std::endl;
                            if (mode == TESTING_MODE) {
                                curState = ST_Exit;
                                exitFlag = true;
                            } else {
                                curState = ST_Main;
                            }
                        } else if (width <= 0 || height <= 0 || width % 2 == 0 || height % 2 == 0) {
                            std::cout << "Maze dimensions must be positive odd numbers. Try again." << std::endl;
                            if (mode == TESTING_MODE) {
                                curState = ST_Exit;
                                exitFlag = true;
                            } else {
                                curState = ST_Main;
                            }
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
                    std::cout << "Invalid menu input! Please enter a number between 1 and 3." << std::endl;
                    std::cin.clear();
                    std::cin.ignore(1000, '\n');
                }
            }

        } else if (curState == ST_SolveMaze) {
            
            
            mcpp::Coordinate basePoint = FindBasePoint(); // Find the base point
            std::vector<std::vector<char>> mazeStructure = FindMazeDimensions(basePoint); // Find the maze dimensions
            printSolveMazeMenu();
            int menuItem = 0;
            std::cin >> menuItem;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << "Error: input a valid number between 1 and 3...." << std::endl;
            } else if (menuItem == 1 || menuItem == 2) {
                if (mazeReady) {


                    if (menuItem == 1) {
                        

                        manualSolveMaze(mazeStructure, basePoint, mode);
                        std::cout << "Manual solving mode activated." << std::endl;
                    } else if (menuItem == 2) {
                        std::cout << "Solving maze automatically..." << std::endl;

              
                    
                        // Call the solveMaze function to find a solution
                        std::vector<std::vector<char>> solution;
                        if (solveMaze(mazeStructure, solution, basePoint)) {
                            
                            std::cout << "Maze solved successfully!" << std::endl;
                            printMaze(solution);
                        } else {
                            std::cout << "Failed to solve the maze." << std::endl;
                        }
                        
                    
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


