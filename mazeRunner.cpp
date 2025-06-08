#include <iostream>
#include <exception>
#include <mcpp/mcpp.h>

#include "./headers/menuUtils.h"
#include "./headers/MazeReadWriteUtils.h"
#include "./headers/mazeSolver.h"
#include "./headers/MazeGenerator.h"

#define NORMAL_MODE 0
#define TESTING_MODE 1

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
    std::vector<ModifiedBlock> modifiedBlocks; // Track modified blocks
    int mode = NORMAL_MODE;

    try {
        if (argc > 1) {
            if (argc > 2) {
                throw std::invalid_argument("Can only read one command line argument, you entered more");
            }
            std::string input(argv[1]);
            if (input != "-testmode") {
                throw std::invalid_argument("Enter argument `-testmode` if you need to operate in testing mode");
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
            mcpp::Coordinate testPosition(4848, 71, 4369); // this is a *magic* number provided in the assignment docs
            mc.setPlayerTilePosition(testPosition);
            // print the coordinates for sanity.
            std::cout << "[TESTMODE]: Player teleported to coordinates (" << testPosition.x << ", " << testPosition.y << ", " << testPosition.z << ")" << std::endl;
        } catch (std::exception &e) {
            // originaly was gonna crash the program here but assigment docs seem
            // to suggest that fatal crashes aren't allowed, and logging is
            // better. Although i'd reasonably think that something like this
            // failing is a critical error and should crash. -- bashir
            std::cout << "[TESTMODE]: Failed to teleport player: " << e.what() << std::endl;
        }
    }

    printStartText();

    while (curState != ST_Exit) {
        if (curState == ST_Main) {
            printMainMenu();
            int menuItem = 0;
            std::cin >> menuItem;

            if (menuItem == 1) {
                curState = ST_GetMaze;
            } else if (menuItem == 2) {
                if (mazeReady) {
                    buildMazeInMinecraft(mazeStructure, basePoint, modifiedBlocks); // updated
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
                    clearMazeInMinecraft(modifiedBlocks); // updated
                }
                curState = ST_Exit;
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
                    continue; // we also arent allowed to use continuye etc here
                }
                
                // Get maze dimensions from user
                int width, height;
                std::cout << "Enter the length and width of maze:" << std::endl;
                std::cin >> width >> height;
                
                // Validate input
                if (width < 5 || height < 5) {
                    std::cout << "Maze dimensions must be at least 5x5. Try again." << std::endl;
                    continue;
                }
                
                mazeStructure = createRandomMazeGrid(width, height, mode);
                mazeReady = true;
                std::cout << "Generated new maze:" << std::endl;
                printMaze(mazeStructure);
                curState = ST_Main;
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

                         
                    } else if (menuItem == 2) {
                          std::cout << "TODO: Not implemented yet." << std::endl;
                        //std::vector<std::vector<char>> solution;
                       /*  bool solved = solveMaze(mazeStructure, solution);
                        if (solved) {
                            std::cout << "Maze solved successfully!" << std::endl;
                            printMaze(solution);
                        } else {
                            std::cout << "The maze is unsolvable." << std::endl;
                        }
                    }*/
                } else {
                    std::cout << "You must first read or generate a maze before solving it." << std::endl;
                }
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
    return EXIT_SUCCESS;
}
