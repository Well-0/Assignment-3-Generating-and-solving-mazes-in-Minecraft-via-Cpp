// TODOs for Maze Solver implementation:
//
// 1. Create MazeSolver.h and (optionally) MazeSolver.cpp to hold maze solving logic.

 
/*  
* Contract:
? (a) The maze contains exactly one entrance.
? (b) The maze is perfect—i.e., it contains no loops or isolated sections.
? (c) The maze structure adheres to the specified height and width, and uses only valid characters.
* (d) The maze is solvable, meaning there is a path from the entrance to the exit.
* (e) The maze is represented as a 2D grid of characters, where 'x' represents walls and '.' represents paths.
*/

 
#include "./headers/menuUtils.h"
#include "./headers/MazeReadWriteUtils.h"
#include "./headers/mazeSolver.h"
 
#include <iostream>
#include <vector>
#include <queue>
#include <utility> // for std::pair
#include <algorithm> // for std::find
#include <mcpp/mcpp.h>

void manualSolveMaze(const std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint, int mode){
 
    mcpp::MinecraftConnection mc;
    //param for TESTING_MODE
    if (mode == 1) {
     


      

    //calculate the entrance position based on the maze dimensions
    int mazeHeight = maze.size();
    int mazeWidth = maze[0].size();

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
     std::cout << "[TESTMODE]: Current player position: (" 
              << currentPos.x << ", " 
              << currentPos.y << ", " 
              << currentPos.z << ")" << std::endl;

    

    
     
    }
}


    
     
 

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
