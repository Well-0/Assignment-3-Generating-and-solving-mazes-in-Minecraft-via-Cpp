#ifndef MAZE_SOLVER_H
#define MAZE_SOLVER_H

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <utility> // for std::pair
#include <algorithm> // for std::find
#include <mcpp/mcpp.h>
#include "MazeReadWriteUtils.h"


//Manual solving mode
void manualSolveMaze(const std::vector<std::vector<char>>& maze, mcpp::Coordinate& basePoint, int mode);
 


// Linked list node for coordinates
struct Node {
    mcpp::Coordinate coord;
    Node* next;
    Node(mcpp::Coordinate c);
};

// Linked list for BFS
class LinkedList {
    Node* head;
    Node* tail;
public:
    LinkedList();
    void push(mcpp::Coordinate c);
    mcpp::Coordinate pop();
    void setHeadToExit(const mcpp::Coordinate& currentPosCoord);
    void setTailToExit(const mcpp::Coordinate& currentPosCoord);
    void reverse();
    bool empty();
    ~LinkedList();
};

//BFS  algorithm to solve the maze
bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution, 
               mcpp::Coordinate& basePoint);


class PathFinder {
private:
    mcpp::MinecraftConnection& mc;
    mcpp::Coordinate target;
    mcpp::Coordinate start;
    mcpp::Coordinate basePoint;
    LinkedList& q;  // Reference to the queue
    const std::vector<std::vector<char>>& maze;
    std::vector<std::vector<bool>> visited;
    std::vector<std::vector<mcpp::Coordinate>> parent;
    bool playerFound;
    
public:
    PathFinder(mcpp::MinecraftConnection& connection,
               mcpp::Coordinate startPos,
               mcpp::Coordinate targetPos,
               mcpp::Coordinate base,
               LinkedList& queue,
               const std::vector<std::vector<char>>& mazeData)
        : mc(connection), start(startPos), target(targetPos), 
          basePoint(base), q(queue), maze(mazeData), playerFound(false) {
        
    };
    void findPath(); 
    bool isCorner(mcpp::Coordinate pos); // Check if a position is a corner in the maze
     
    //recursive function to find corners
    void findCorners(mcpp::Coordinate currentPos, std::vector<mcpp::Coordinate>& corners, int searchRadius);
    
};
    void buildPathInMinecraft(const std::vector<mcpp::Coordinate>& path);

    void PathFinder::findPath() {
        // This is a placeholder for the actual pathfinding logic

        q.push(start); // Start from the player's current position

        mcpp::Coordinate currentPos = target; // Start from the exit

         int searchRadius = 4;
    std::cout << "[DEBUG] Search radius set to " << searchRadius << std::endl;

    visited[currentPos.z - basePoint.z][currentPos.x - basePoint.x] = true; // Mark currentPos as visited
    parent[currentPos.z - basePoint.z][currentPos.x - basePoint.x] = currentPos; // Set parent of currentPos to itself

    int visited_x = currentPos.x - basePoint.x; // Relative x position in the maze
    int visited_z = currentPos.z - basePoint.z; // Relative z position in the maze
   
    int dx[] = {0, 1, 0, -1};
    int dz[] = {1, 0, -1, 0}; // Directions: up, right, down, left
    std::string directions[] = {"South", "East", "North", "West"};
    std::vector<mcpp::Coordinate> corners;
    bool pathFound = false;
    int steps = 0; // Step counter for debugging
       
        currentPos = q.pop(); // Get the current position from the queue
       
         std::cout << "[DEBUG] Processing position (" << currentPos.x << ", " << currentPos.y 
                      << ", " << currentPos.z << ") - Step " << steps << std::endl;

          //check if its a corner
        findCorners(currentPos, corners, searchRadius);


       //Base case: if we have reached the  exit, we can stop
        if (currentPos == target) {
            
            std::cout << "[DEBUG] TARGET FOUND! Path complete in " << steps << " steps" << std::endl;
            pathFound = true;
            playerFound = true;
            return;
            
        }

      

      
        //there are no oak wood only acacia wood planks
        //findCorners(next, corners, searchRadius);
         
      }
        
    

    void PathFinder::findCorners(mcpp::Coordinate currentPos, std::vector<mcpp::Coordinate>& corners, int searchRadius) {
    
    for (int i = 0; i < 4; ++i) {
           // mcpp::Coordinate next(currentPos.x + dx[i], currentPos.y, currentPos.z + dz[i]);
            
           

        
         
        //check block type at next position
        mcpp::BlockType block = mc.getBlock(currentPos);
        std::cout << "[DEBUG] Block at (" << currentPos.x << ", " << currentPos.y 
                  << ", " << currentPos.z << ") is " << block << std::endl;
        
        // Recursive call with reduced search radius
        //findCorners(next, corners, searchRadius - 1);
    }
}

bool PathFinder::isCorner(mcpp::Coordinate pos) {
    // A corner is defined as a position where you can change direction
    // Count the number of open paths from this position
    
    int dx[] = {0, 1, 0, -1}; // right, down, left, up
    int dz[] = {1, 0, -1, 0}; // south, east, north, west
    
    int openPaths = 0;
    std::vector<int> openDirections;
    
    for (int i = 0; i < 4; ++i) {
        mcpp::Coordinate next(pos.x + dx[i], pos.y, pos.z + dz[i]);
        
        // Convert to maze coordinates
        int maze_x = next.x - basePoint.x;
        int maze_z = next.z - basePoint.z;
        
        // Bounds check
        if (maze_x < 0 || maze_x >= maze[0].size() || 
            maze_z < 0 || maze_z >= maze.size()) {
            continue;
        }
        
        // Check if it's a valid path (not a wall)
        mcpp::BlockType block = mc.getBlock(next);
        if (block != mcpp::Blocks::ACACIA_WOOD_PLANK && block != mcpp::Blocks::OAK_WOOD_PLANK) {
            openPaths++;
            openDirections.push_back(i);
        }
    }
    
    // A corner has exactly 2 open paths that are perpendicular to each other
    // or 3+ open paths (intersection)
    if (openPaths >= 3) {
        std::cout << "[DEBUG] Intersection found at (" << pos.x << ", " << pos.y 
                  << ", " << pos.z << ") with " << openPaths << " open paths" << std::endl;
        return true;
    }
    
    if (openPaths == 2) {
        // Check if the two open paths are perpendicular (not opposite)
        int dir1 = openDirections[0];
        int dir2 = openDirections[1];
        
        // Opposite directions would be (0,2) or (1,3)
        if ((dir1 == 0 && dir2 == 2) || (dir1 == 2 && dir2 == 0) ||
            (dir1 == 1 && dir2 == 3) || (dir1 == 3 && dir2 == 1)) {
            // This is a straight path, not a corner
            return false;
        }
        
        std::cout << "[DEBUG] Corner found at (" << pos.x << ", " << pos.y 
                  << ", " << pos.z << ") - 90 degree turn" << std::endl;
        return true;
    }
    
    return false;
}

     
            
   
        
    


#endif // MAZE_SOLVER_H