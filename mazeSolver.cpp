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

void manualSolveMaze(const std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint){
//Assuming that the player builds the maze when they're at 48 63 -40 
//the player would go rowlength - 1( 9- 1 = 8) blocks to the right 
// Z coordinate + 8 
 
//columnlength - 1 (7 - 1 = 6) blocks down to reach the entrance of the maze  
//X Coordinate + 6 blocks forward
//Y coordinate remains the same

//teleport the player to the entrance of the maze

    mcpp::MinecraftConnection mc;
    
    //int entranceRow = 8; // Assuming entrance is at the top-left corner
    //int entranceCol = 6; // Adjust as needed based on maze structure

    //calculate the entrance position based on the maze dimensions
    int mazeHeight = maze.size();
    int mazeWidth = maze[0].size();

    // Calculate the coordinates to teleport the player to the entrance of the maze
    mcpp::Coordinate currentPos = mc.getPlayerTilePosition();
     std::cout << "Current player position: (" 
              << currentPos.x << ", " 
              << currentPos.y << ", " 
              << currentPos.z << ")" << std::endl;

   currentPos.x = currentPos.x + (mazeWidth - 1); // Adjust X coordinate to the right based on maze width
   currentPos.y = currentPos.y; // Keep Y coordinate the same
   currentPos.z = currentPos.z +  (mazeHeight - 1); // Adjust Z coordinate down based on maze height

    // Teleport the player to the calculated entrance position

   mc.setPlayerTilePosition(currentPos); // Teleport the player to the entrance

    std::cout << "Teleported to maze entrance at: (" 
              << currentPos.x << ", " 
              << currentPos.y << ", " 
              << currentPos.z << ")" << std::endl;
    
    
    std::cout << "Manually solving successful." << std::endl;
     
    return void();
}
 

//TODO: Currently not working, needs to be implemented
bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution){
    // Implement a maze solving algorithm (e.g., BFS or DFS)
    // This is a placeholder implementation; you should replace it with actual logic.
    
    int height = maze.size();
    if (height == 0) return false;
    int width = maze[0].size();

    solution = maze; // Start with the original maze as the solution

    // Example: Mark the entrance and exit points
    mcpp::Coordinate entrance(0, 0, 0); // Assume entrance is at (0, 0)
    mcpp::Coordinate exit(height - 1, width - 1, 0); // Assume exit is at bottom-right corner

    // Placeholder for actual pathfinding logic
    solution[entrance.x][entrance.y] = 'E'; // Mark entrance
    solution[exit.x][exit.y] = 'X'; // Mark exit

    return true; // Indicate that the maze was solved
}

// 2. Implement a function to solve the maze automatically (e.g., using BFS or DFS).
//    - Function signature: bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution);

// 3. Implement a function to display the solution path or escape route.

// 4. Integrate the solver into the menu (option 2 in "Solve Maze").

// 5. (Optional) Implement manual solving mode (option 1 in "Solve Maze").


// 6. Add error handling for unsolvable mazes.

// 7. (Optional) Add visualization of the solution in Minecraft.
