#ifndef MAZE_SOLVER_H
#define MAZE_SOLVER_H

#include <iostream>
#include <vector>
#include <queue>
#include <utility> // for std::pair
#include <algorithm> // for std::find
#include <mcpp/mcpp.h>
#include "MazeReadWriteUtils.h"


//Manual solving mode
void manualSolveMaze(const std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint, int mode);
//Assuming that the player builds the maze when they're at 48 63 -40 
//the player would go rowlength - 1( 9- 1 = 8) blocks to the right 
// Z coordinate + 8 
 
//columnlength - 1 (7 - 1 = 6) blocks down to reach the entrance of the maze  
//X Coordinate + 6 blocks forward
//Y coordinate remains the same

//teleport the player to the entrance of the maze

//BFS or DFS algorithm to solve the maze
bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution);









#endif // MAZE_SOLVER_H