
#include "./headers/menuUtils.h"
#include "./headers/MazeReadWriteUtils.h"
#include "./headers/mazeSolver.h"
 
#include <iostream>
#include <vector>
#include <queue>
#include <utility> // for std::pair
#include <algorithm> // for std::find
#include <mcpp/mcpp.h>
#include <cstdlib>
#include <ctime>

/*  
* Contract:
? (a) The maze contains exactly one entrance.
? (b) The maze is perfect—i.e., it contains no loops or isolated sections.
? (c) The maze structure adheres to the specified height and width, and uses only valid characters.
* (d) The maze is solvable, meaning there is a path from the entrance to the exit.
* (e) The maze is represented as a 2D grid of characters, where 'x' represents walls and '.' represents paths.
*/


void manualSolveMaze(const std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint, int mode){

    //vector for spaces within the maze the player can teleport to
    std::vector<mcpp::Coordinate> freeSpaces;
   
    
 
    mcpp::MinecraftConnection mc;
    //param for TESTING_MODE
    if (mode == 1) {
     
    //calculate the entrance position based on the maze dimensions
    int mazeHeight = maze.size();
    int mazeWidth = maze[0].size();

    //srand within maze dimensions
    std::srand(static_cast<unsigned int>(std::time(nullptr))); // Seed the random number generator
 

    // Calculate the coordinates to teleport the player to the entrance of the maze
    mcpp::Coordinate currentPos = mc.getPlayerTilePosition();
     std::cout << "[TESTMODE]: Current player position: (" 
              << currentPos.x << ", " 
              << currentPos.y << ", " 
              << currentPos.z << ")" << std::endl;

   currentPos.x = currentPos.x + (mazeWidth - 1); // Adjust X coordinate to the right based on maze width
   currentPos.y = currentPos.y; // Keep Y coordinate the same
   currentPos.z = currentPos.z +  (mazeHeight - 1); // Adjust Z coordinate down based on maze height

    // Teleport the player to the calculated entrance position

   mc.setPlayerTilePosition(currentPos); // Teleport the player to the entrance

    std::cout << "[TESTMODE]: Teleported to maze entrance at: (" 
              << currentPos.x << ", " 
              << currentPos.y << ", " 
              << currentPos.z << ")" << std::endl;
    
    
    std::cout << "[TESTMODE]: Manually solving successful." << std::endl;
     
    return void();
    }
    else{
        
    //calculate the entrance position based on the maze dimensions
    int mazeHeight = maze.size();
    int mazeWidth = maze[0].size();

    // Calculate the coordinates to teleport the player to the entrance of the maze
    mcpp::Coordinate currentPos = mc.getPlayerTilePosition();
     std::cout << "Current player position: (" 
              << currentPos.x << ", " 
              << currentPos.y << ", " 
              << currentPos.z << ")" << std::endl;

        // You cannot modify a const reference; if you need a modifiable copy, create one:
         std::vector<std::vector<char>> modifiableMaze = maze;
         for (int i = 0; i < mazeHeight; ++i) {
             for (int j = 0; j < mazeWidth; ++j) {
                 if (modifiableMaze[i][j] == '.'){
                    freeSpaces.push_back(mcpp::Coordinate(currentPos.x + j, currentPos.y, currentPos.z + i));
                    } else if (modifiableMaze[i][j] == 'x') {
                        // If it's a wall, you might want to do something else, like logging or skipping
                        continue;
                 }
                
                  
             }
         }
    // Teleport the player to a random free space within the maze
    if (!freeSpaces.empty()) {
        int randomIndex = std::rand() % freeSpaces.size(); // Get a random index
        mcpp::Coordinate randomFreeSpace = freeSpaces[randomIndex]; // Get the random free space coordinate
        mc.setPlayerTilePosition(randomFreeSpace); // Teleport the player to the random free space

        std::cout << "Teleported to random free space at: (" 
                  << randomFreeSpace.x << ", " 
                  << randomFreeSpace.y << ", " 
                  << randomFreeSpace.z << ")" << std::endl;
    } else {
        std::cout << "No free spaces available in the maze." << std::endl;

    

    
     
    }
}}


    
     
 

 //TODO: Currently , doesnt handle the maze solving logic.
bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution) {
    // Implement a maze solving algorithm (e.g., BFS or DFS)
    // This is a placeholder implementation; you should replace it with actual logic.
    
    //int height = maze.size();
    //if (height == 0) return false;
    //int width = maze[0].size();

   

    // Example: Mark the entrance and exit points
     

    // Placeholder for actual pathfinding logic
 

    return true; // Indicate that the maze was solved
}

// 2. Implement a function to solve the maze automatically (e.g., using BFS or DFS).
//    - Function signature: bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution);

// 3. Implement a function to display the solution path or escape route.

// 4. Integrate the solver into the menu (option 2 in "Solve Maze").

// 5. (Optional) Implement manual solving mode (option 1 in "Solve Maze").


// 6. Add error handling for unsolvable mazes.

// 7. (Optional) Add visualization of the solution in Minecraft.
