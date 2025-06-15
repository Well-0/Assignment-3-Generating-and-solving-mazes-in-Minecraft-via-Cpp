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
#include <chrono>
#include <thread>

// Function to find the dimensions of the maze


mcpp::Coordinate FindBasePoint();

 std::vector<std::vector<char>> FindMazeDimensions(mcpp::Coordinate& basePoint);
//Manual solving mode
void manualSolveMaze(const std::vector<std::vector<char>>& scannedMaze, mcpp::Coordinate& basePoint, int mode);
 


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
bool solveMaze(const std::vector<std::vector<char>>& scannedMaze, std::vector<std::vector<char>>& solution, 
               mcpp::Coordinate& basePoint);


class PathFinder {
private:
    mcpp::MinecraftConnection& mc;
    mcpp::Coordinate start;
    mcpp::Coordinate target;
    
    mcpp::Coordinate basePoint;
    //  LinkedList& q;  // Reference to the queue
    //  const std::vector<std::vector<char>>& maze;
    std::vector<std::vector<bool>> visited;
    std::vector<std::vector<mcpp::Coordinate>> parent;


    //  bool exitFound = false;
    //   int openPaths = 0;
    std::vector<int> openDirections;
    int dir = 0;
enum class PathType {
    
    DEAD_END,
    STRAIGHT_PATH,
    CORNER,
    INTERSECTION
    
};
    PathType currentPathType;

    
public:
    PathFinder(mcpp::MinecraftConnection& connection,
               mcpp::Coordinate startPos,
               mcpp::Coordinate targetPos,
               mcpp::Coordinate base,
               LinkedList& queue,
               const std::vector<std::vector<char>>& mazeData,std::vector<std::vector<bool>> visitedData = std::vector<std::vector<bool>>(),
               std::vector<std::vector<mcpp::Coordinate>> parentData = std::vector<std::vector<mcpp::Coordinate>>())
        : mc(connection), start(startPos), target(targetPos), 
          basePoint(base),  visited(mazeData.size(), std::vector<bool>(mazeData[0].size(), false)),
            parent(mazeData.size(), std::vector<mcpp::Coordinate>(mazeData[0].size()))
        
   {};
    
       
    bool isWall(mcpp::Coordinate Currentpos);
    //recursive function to find corners
      std::vector<int> findPath(mcpp::Coordinate currentPos, std::vector<mcpp::Coordinate>& corners);
     void findShortestPath(mcpp::Coordinate currentPos, const std::vector<int>& openPaths); 
    
        
    
    void setPathType(PathType type) {
        currentPathType = type;
    }

    std::string getPathTypeString() const {
        switch(currentPathType) {
            case PathType::DEAD_END: return "Dead End";
            case PathType::STRAIGHT_PATH: return "Straight Path";
            case PathType::CORNER: return "Corner";
            case PathType::INTERSECTION: return "Intersection";
           
        }
    }
         
    
};
   
     
         

 

    inline std::vector<int> PathFinder::findPath(mcpp::Coordinate currentPos, std::vector<mcpp::Coordinate>& corners) {
    
        
        //mcpp::Coordinate next(currentPos.x + dx[i], currentPos.y, currentPos.z + dz[i]);
      
         
         dir = 0;
        openDirections.clear();

       
   
    //    std::cout << "[DEBUG] Player start position: (" 
     //             << start.x << ", " << start.y << ", " 
    //              << start.z << ")" << std::endl; 
       
        
        // Recursive call with reduced search radius
        //findCorners(next, corners, searchRadius - 1);
         int dx[] = {0, 1, 0, -1}; // Directions:  right, left
        int dz[] = {1, 0, -1, 0}; // Directions: up, down

         for (dir = 0; dir < 4 ; dir++) {
           isWall(mcpp::Coordinate(currentPos.x + dx[dir], currentPos.y, currentPos.z + dz[dir]));
            

         }

          
        // Check if its a corner , an intersection, a straight path ,or a dead end
        bool isDeadEnd = (openDirections.size() <= 1);
        bool isIntersection = (openDirections.size() > 2);
        bool isStraightPath = (openDirections.size() == 2);
        bool isCorner =  (openDirections.size() == 2 && 
            (std::abs(openDirections[0] - openDirections[1]) != 2));


     

        if (isDeadEnd) {
             setPathType(PathType::DEAD_END);
     //       std::cout << "[DEBUG] Dead end at (" 
     //                 << currentPos.x << ", " << currentPos.y << ", " 
     //                 << currentPos.z << ")" << std::endl;

            //return the only open direction if it exists
            if ( openDirections.size() == 1) {
     //           std::cout << "[DEBUG] Returning only open direction: " 
      //                    << openDirections[0] << std::endl;
                return { openDirections[0] }; // Return the only open direction
            } 
            if (visited[currentPos.z - basePoint.z][currentPos.x - basePoint.x]) {
        //        std::cout << "[DEBUG] Current position already visited, backtracking." << std::endl;
            }
            
                //use visited and parent to backtrack previous position
             

                //until the position is an intersection
                 
                while(true) {

            mcpp::Coordinate previousPos = parent[currentPos.z - basePoint.z][currentPos.x - basePoint.x];

                



       //         std::cout << "[DEBUG] Backtracking to previous position: (" 
        //                  << previousPos.x << ", " << previousPos.y << ", " 
        //                  << previousPos.z << ")" << std::endl;

                // int openPathCount = 0;
                 for (int i = 0; i < 4; i++) {
            mcpp::Coordinate nextPos(previousPos.x + dx[i], previousPos.y, previousPos.z + dz[i]);
                 mcpp::BlockType block = mc.getBlock(nextPos);
                   if (block == mcpp::Blocks::AIR || block == mcpp::Blocks::BLUE_CARPET) {
                // openPathCount++;
            }
                 currentPos = previousPos;
                
            }
            }
            
        } else if (isIntersection) {

            setPathType(PathType::INTERSECTION);
     //       std::cout << "[DEBUG] Intersection at (" 
     //               << currentPos.x << ", " << currentPos.y << ", " 
      //              << currentPos.z << ")" << std::endl;
            
            // Check visited positions and remove those directions
            std::vector<int> validDirections = openDirections;
            
            // Check each direction (assuming 3+ directions for intersection)
            if (openDirections.size() >= 3) {
                
                mcpp::Coordinate nextPos1(currentPos.x + dx[openDirections[0]], currentPos.y, currentPos.z + dz[openDirections[0]]);
                mcpp::Coordinate nextPos2(currentPos.x + dx[openDirections[1]], currentPos.y, currentPos.z + dz[openDirections[1]]);
                mcpp::Coordinate nextPos3(currentPos.x + dx[openDirections[2]], currentPos.y, currentPos.z + dz[openDirections[2]]);
              
                
                // Remove visited directions
                if (visited[nextPos1.z - basePoint.z][nextPos1.x - basePoint.x]) {
                    validDirections.erase(std::remove(validDirections.begin(), validDirections.end(), openDirections[0]), validDirections.end());
                }
                if (visited[nextPos2.z - basePoint.z][nextPos2.x - basePoint.x]) {
                    validDirections.erase(std::remove(validDirections.begin(), validDirections.end(), openDirections[1]), validDirections.end());
                }
                if (visited[nextPos3.z - basePoint.z][nextPos3.x - basePoint.x]) {
                    validDirections.erase(std::remove(validDirections.begin(), validDirections.end(), openDirections[2]), validDirections.end());
                }

                // Check 4th direction if it exists
                if (openDirections.size() > 3) {
                    mcpp::Coordinate nextPos4(currentPos.x + dx[openDirections[3]], currentPos.y, currentPos.z + dz[openDirections[3]]);
                    if (visited[nextPos4.z - basePoint.z][nextPos4.x - basePoint.x]) {
                        validDirections.erase(std::remove(validDirections.begin(), validDirections.end(), openDirections[3]), validDirections.end());
                    }
                }
            }
    
    if (validDirections.empty()) {
     //   std::cout << "[DEBUG] All directions at intersection are visited!" << std::endl;
        setPathType(PathType::DEAD_END);
        return {};
    }
    
        return validDirections; // Return only unvisited directions
 // Return all open paths from an intersection
        } else if  (isCorner) {

                    setPathType(PathType::CORNER);
      //      std::cout << "[DEBUG] Corner at (" 
       //               << currentPos.x << ", " << currentPos.y << ", " 
       //               << currentPos.z << ")" << std::endl;

            mcpp::Coordinate nextPos1(currentPos.x + dx[openDirections[0]], currentPos.y, currentPos.z + dz[openDirections[0]]);
            mcpp::Coordinate nextPos2(currentPos.x + dx[openDirections[1]], currentPos.y, currentPos.z + dz[openDirections[1]]);

            if (visited[nextPos1.z - basePoint.z][nextPos1.x - basePoint.x] || 
                visited[nextPos2.z - basePoint.z][nextPos2.x - basePoint.x]) {
          //      std::cout << "[DEBUG] One of the next positions is already visited." << std::endl;
                // If one of the next positions is visited, return the other direction
                if (visited[nextPos1.z - basePoint.z][nextPos1.x - basePoint.x]) {
                    return { openDirections[1] }; // Return second direction
                } else {
                    return { openDirections[0] }; // Return first direction
                }
            }
                 return openDirections;
          
        } else if (isStraightPath) {

             setPathType(PathType::STRAIGHT_PATH);
       
       

            //find out which path is closer to the player
             
            mcpp ::Coordinate nextPos1(currentPos.x + dx[openDirections[0]], currentPos.y, currentPos.z + dz[openDirections[0]]);
            mcpp ::Coordinate nextPos2(currentPos.x + dx[openDirections[1]], currentPos.y, currentPos.z + dz[openDirections[1]]);
          
            // Check if either position is visited
            //use the other position

            if (visited[nextPos1.z - basePoint.z][nextPos1.x - basePoint.x] || 
                visited[nextPos2.z - basePoint.z][nextPos2.x - basePoint.x]) {
              //  std::cout << "[DEBUG] One of the next positions is already visited." << std::endl;
                // If one of the next positions is visited, return the other direction
                if (visited[nextPos1.z - basePoint.z][nextPos1.x - basePoint.x]) {
                    return   { openDirections[1] }; // Return second direction
                } else {
                    return  { openDirections[0] }; // Return first direction
                }
            }


            
            //compare with  target position
     //       std::cout << "[DEBUG] Comparing distances to target from next positions: "
     //                << "NextPos1 (" << nextPos1.x << ", " << nextPos1.y << ", " << nextPos1.z << ") "
      //                << "and NextPos2 (" << nextPos2.x << ", " << nextPos2.y << ", " << nextPos2.z << ")" 
     //                << std::endl;
             
            auto distance = [](const mcpp::Coordinate& a, const mcpp::Coordinate& b) {
                int dx = a.x - b.x;
                int dy = a.y - b.y;
                int dz = a.z - b.z;
                return dx * dx + dy * dy + dz * dz; // squared distance
            };

              double dist1 = distance(nextPos1, start);
              double dist2 = distance(nextPos2, start);
              
      //      std::cout << "[DEBUG] Distance to target: NextPos1=" << dist1 << ", NextPos2=" << dist2 << std::endl;
             
            if  (dist1 > dist2) {
               return  { openDirections[0] }; // Keep first direction
            } else {
                return  { openDirections[1] }; // Keep second direction
            }
        
      return openDirections;
    }
    return {}; // No valid path found
}

    
inline bool PathFinder::isWall( mcpp::Coordinate Currentpos) {
    // A corner is defined as a position where you can change direction
    // Count the number of open paths from this position
    
    
    if (mcpp::BlockType block = mc.getBlock(Currentpos); 
        block == mcpp::Blocks::ACACIA_WOOD_PLANK ) {
    //    std::cout << "[DEBUG] Found ACACIA_WOOD_PLANK at (" 
     //             << Currentpos.x << ", " << Currentpos.y << ", " 
     //             << Currentpos.z << ")" << std::endl;
            // Store the direction of the open path
            
            
      
  
        // Check if it's a valid path (not a wall)
      
    
    
   
    
    return true;
    }
   // std::cout << "[DEBUG] Found open path at ("
    //          << Currentpos.x << ", " << Currentpos.y << ", " 
    //          << Currentpos.z << ")" << std::endl;
  
    openDirections.push_back(dir); // Store the direction of the open path
    return false; // Not a wall
}

  

   

 inline void PathFinder::findShortestPath(mcpp::Coordinate currentPos, const std::vector<int>& openPaths){

    // Build the path in Minecraft based on the current position and open paths
    mcpp::MinecraftConnection mc;
    

    //read maze and find out all valid paths ('.' characters)
   
    //until current pos is not a wall or the exit is found
    
     

        int dx[] = {0, 1, 0, -1}; // Directions: right, left
        int dz[] = {1, 0, -1, 0}; // Directions: up, down

      int direction = openPaths[0];
        
        mcpp::Coordinate nextPos(currentPos.x + dx[direction], currentPos.y, currentPos.z + dz[direction]);


        // Check if the next position is the exit
        
        
        //std::cout << "[DEBUG] Finding path at (" << nextPos.x << ", " << nextPos.y << ", " << nextPos.z << ")" << std::endl;
        
                 
        //mc.setBlock(nextPos, mcpp::Blocks::PURPLE_CARPET); // Place lime carpet at next position
        //std::this_thread::sleep_for(std::chrono::milliseconds(500)); // Add a small delay for visibility


        // Mark the next position as visited
        visited[(nextPos.z - basePoint.z)][(nextPos.x - basePoint.x)] = true;
        parent[(nextPos.z - basePoint.z)][(nextPos.x - basePoint.x)] = currentPos; // Set parent of next position

         
 // Decrease the count of valid paths



}
    



 
#endif // MAZE_SOLVER_H
   
        
    


