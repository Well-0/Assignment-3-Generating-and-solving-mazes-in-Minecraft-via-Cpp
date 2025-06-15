
#include "./headers/menuUtils.h"
#include "./headers/MazeReadWriteUtils.h"
#include "./headers/mazeSolver.h"
 
#include <iostream>
#include <vector>
#include <queue>
#include <utility> // for std::pair
#include <algorithm> // for std::find
#include <mcpp/mcpp.h>
#include <cstdlib> // for std::srand and std::rand
#include <ctime> // for std::time
#include <thread>
#include <chrono>


/*  
* Contract:
? (a) The maze contains exactly one entrance.
? (b) The maze is perfect—i.e., it contains no loops or isolated sections.
? (c) The maze structure adheres to the specified height and width, and uses only valid characters.
? (d) The basePoint is always diagonally up right of the player.
* (e) The maze is solvable, meaning there is a path from the entrance to the exit.
* (f) The maze isof an appropriate size, and is represented as a 2D grid of characters, where 'x' represents walls and '.' represents paths.
*/


/*     */ 
mcpp::Coordinate FindBasePoint() {

    mcpp::MinecraftConnection mc;
    mcpp::Coordinate currentPos = mc.getPlayerPosition();

    // Basepoint is always diagonally up right of the player
    mcpp::Coordinate basePoint(currentPos.x + 1, currentPos.y, currentPos.z + 1);

    std::cout << "Base point found at: (" 
              << basePoint.x << ", " << basePoint.y << ", " << basePoint.z << ")" << std::endl;


    return basePoint; // Return the base point coordinate
}

 std::vector<std::vector<char>> FindMazeDimensions( mcpp::Coordinate& basePoint) {

    mcpp::MinecraftConnection mc;
   

    std::vector<std::vector<char>> scannedMaze;

    //Basepoint will always be diagonally up right of the player
    

     //Scan area until walls end
      std::cout << "Starting maze scan from basepoint: (" 
              << basePoint.x << ", " << basePoint.y << ", " << basePoint.z << ")" << std::endl;

     int width = 0;
    mcpp::Coordinate scanPos = basePoint;

    bool widthFound = false;

    while (!widthFound) {
        mcpp::BlockType block = mc.getBlock(scanPos);

         if (
            block == mcpp::Blocks::ACACIA_WOOD_PLANK ||
            block == mcpp::Blocks::BLUE_CARPET) {
            width++;
            scanPos.x++;
        } else {
            // Hit boundary - stop scanning width
            widthFound = true;
        }
        
        if (width > 100) {
            std::cerr << "[ERROR] Maze width exceeded safety limit of 100 blocks" << std::endl;
            return {}; // Return empty maze if width exceeds limit
        }
    }

     std::cout << " Detected maze width: " << width << std::endl;

      int height = 0;
    scanPos = basePoint;
    bool heightFound = false;
    
    while (!heightFound) {
        mcpp::BlockType block = mc.getBlock(scanPos);
        
        // Check if this is a wall or path block
        if (block == mcpp::Blocks::ACACIA_WOOD_PLANK)
             {
            height++;
            scanPos.z++;
        } else {
            // Hit boundary - stop scanning height
            break;
        }
        
        // Safety check to prevent infinite loops
        if (height > 100) {
            std::cerr << "[ERROR] Maze height exceeded safety limit of 100 blocks" << std::endl;
            return {}; // Return empty maze if height exceeds limit
        }
    }

    std::cout << " Detected maze height: " << height << std::endl;

     scannedMaze.resize(height);

     for (int z = 0; z < height; z++) {
        scannedMaze[z].resize(width);
        for (int x = 0; x < width; x++) {
            mcpp::Coordinate checkPos(basePoint.x + x, basePoint.y, basePoint.z + z);
            mcpp::BlockType block = mc.getBlock(checkPos);
            
            // Convert block types to maze characters
            if (block == mcpp::Blocks::AIR ) {
                scannedMaze[z][x] = '.';  // Path
            } else if (block == mcpp::Blocks::BLUE_CARPET) {
                scannedMaze[z][x] = 'o';  // exit
            } else {
                scannedMaze[z][x] = 'x';  // Wall
            }
        }
    }

        std::cout << " Scanned maze structure:" << std::endl;
        for (int z = 0; z < height; z++) {
            std::cout << "Row " << z << ": ";
            for (int x = 0; x < width; x++) {
                std::cout << scannedMaze[z][x];
            }
            std::cout << std::endl;
        }

         std::cout << " Maze scanning completed. Dimensions: " 
              << width << " x " << height << std::endl;

    return scannedMaze; // Return the scanned maze structure

}

/**
 * 
 * @param mazeStructure, maze & 
 * @param basePoint have nothing to do with the maze structure created and used in the program
 * * They have been dynamcially created and are used to find the exit of the maze.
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
        
        std::cout << "[TESTMODE]: Maze dimensions - Height: " << mazeHeight 
                  << ", Width: " << mazeWidth << std::endl;
        std::cout << "[TESTMODE]: Loop will run from i=" << (mazeWidth - 1) 
                  << " down to i=0" << std::endl;

        // Check if maze is valid
        if (mazeHeight == 0) {
            std::cout << "[TESTMODE]: ERROR - Maze height is 0!" << std::endl;
            return;
        }
        if (mazeWidth == 0) {
            std::cout << "[TESTMODE]: ERROR - Maze width is 0!" << std::endl;
            return;
        }

        // Print the actual maze data
        std::cout << "[TESTMODE]: Actual maze data:" << std::endl;
        for (int row = 0; row < mazeHeight; row++) {
            std::cout << "Row " << row << ": ";
            for (int col = 0; col < mazeWidth; col++) {
                std::cout << maze[row][col];
            }
            std::cout << std::endl;
        }

        //srand within maze dimensions
        std::srand(static_cast<unsigned int>(std::time(nullptr))); // Seed the random number generator
 
        // Get current position as the base reference point
        mcpp::Coordinate currentPos = mc.getPlayerTilePosition();
        std::cout << "[TESTMODE]: Current player position: (" 
                  << currentPos.x << ", " 
                  << currentPos.y << ", " 
                  << currentPos.z << ")" << std::endl;

        // Search second-to-last row of the maze to find the entrance
        bool entranceFound = false;
        int entranceRow = mazeHeight - 2; // Second-to-last row where entrance actually is
        for (int i = mazeWidth - 1; i >= 0; --i) {
            std::cout << "[TESTMODE]: Checking maze index: (" 
                      << entranceRow << ", " << i << ") = '" << maze[entranceRow][i] << "'" << std::endl;
            if (maze[entranceRow][i] == '.') {
                // Calculate the entrance position based on current player position
                mcpp::Coordinate entrancePos;
                entrancePos.x = currentPos.x + (i + 1) ; // current position + column offset
                entrancePos.y = currentPos.y; // Keep same Y level
                entrancePos.z = currentPos.z +( entranceRow + 1); // current position + row offset
                
                std::cout << "[TESTMODE]: Found entrance at maze index: (" 
                          << entranceRow << ", " << i << ")" << std::endl;
                std::cout << "[TESTMODE]: Teleporting to: (" 
                          << entrancePos.x << ", " 
                          << entrancePos.y << ", " 
                          << entrancePos.z << ")" << std::endl;
                
                // Teleport the player to the entrance
                mc.setPlayerTilePosition(entrancePos);
                 
                entranceFound = true;
                break; // Exit loop after finding the first entrance
            }
        }

        if (!entranceFound) {
            std::cout << "[TESTMODE]: No entrance found on row " << entranceRow << "!" << std::endl;
        }
        
        std::cout << "[TESTMODE]: Manually solving successful." << std::endl;
    
    
    return;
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
                    } 
                
                  
             }
         }
    // Teleport the player to a random free space within the maze
    if (!freeSpaces.empty()) {
        std::srand(static_cast<unsigned int>(std::time(nullptr))); // Seed the random number generator
        int randomIndex = std::rand() % freeSpaces.size(); // Get a random index from the free spaces vector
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


    
     
 
// Node constructor
 
Node::Node(mcpp::Coordinate c) : coord(c), next(nullptr) {
 //   std::cout << "[DEBUG] Created node at (" << c.x << ", " << c.y << ", " << c.z << ")" << std::endl;
}

// LinkedList methods
LinkedList::LinkedList() : head(nullptr), tail(nullptr) {
    std::cout << "[DEBUG] Initialized empty LinkedList" << std::endl;
}

// Push method to add coordinate after the head
void LinkedList::push(mcpp::Coordinate c) {
    Node* newNode = new Node(c);
    
    if (!head) {
        head = newNode;
        tail = newNode;
 //       std::cout << "[DEBUG] Added first node: (" << c.x << ", " << c.y << ", " << c.z << ")" << std::endl;
    } else {
        tail->next = newNode;
        tail = newNode;
   //     std::cout << "[DEBUG] Added node at end: (" << c.x << ", " << c.y << ", " << c.z << ")" << std::endl;
    }
}

// Pop method to remove and return the front coordinate
mcpp::Coordinate LinkedList::pop() {
    if (!head) {
  //      std::cout << "[DEBUG] Pop from empty list, returning (0, 0, 0)" << std::endl;
        return mcpp::Coordinate(0, 0, 0);
    }
    Node* temp = head;
    mcpp::Coordinate result = temp->coord;
    head = head->next;
    if (!head) tail = nullptr;
    delete temp;
 //   std::cout << "[DEBUG] Popped coordinate (" << result.x << ", " << result.y << ", " << result.z << ")" << std::endl;
    return result;
}




void LinkedList::setHeadToExit(const mcpp::Coordinate& exitCoord) {
    if (head != nullptr) {
        head->coord = exitCoord;
        std::cout << "[DEBUG] Set head node coordinate to exit: (" 
                  << exitCoord.x << ", " << exitCoord.y << ", " << exitCoord.z << ")" << std::endl;

      
        
    } else {
        std::cout << "[DEBUG] Cannot set head coordinate - list is empty" << std::endl;
        // Optionally create a new node if head is null
        push(exitCoord); 
    }
}

void LinkedList::setTailToExit(const mcpp::Coordinate& exitCoord) {
    if (tail != nullptr) {
        tail->coord = exitCoord;
        std::cout << "[DEBUG] Set tail node coordinate to exit: (" 
                  << exitCoord.x << ", " << exitCoord.y << ", " << exitCoord.z << ")" << std::endl;
    } else {
        std::cout << "[DEBUG] Cannot set tail coordinate - list is empty" << std::endl;
        // Optionally create a new node if tail is null
        push(exitCoord); 
        // Set the new tail to the exit coordinate
    }
}


bool LinkedList::empty() {
    bool isEmpty = head == nullptr;
  //  std::cout << "[DEBUG] Checked if list is empty: " << (isEmpty ? "true" : "false") << std::endl;
    return isEmpty;
}

void LinkedList::reverse() {
    Node* prev = nullptr;
    Node* current = head;
    Node* next = nullptr;
    
    // Also update tail to point to the original head
    tail = head;
    
    while (current != nullptr) {
        next = current->next;  // Store next node
        current->next = prev;  // Reverse the link
        prev = current;        // Move prev forward
        current = next;        // Move current forward
    }
    
    // Update head to point to the original last node
    head = prev;
    
    std::cout << " Reversed the linked list" << std::endl;
}

LinkedList::~LinkedList() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    std::cout << " Destroyed LinkedList" << std::endl;
}




bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution, 
               mcpp::Coordinate& basePoint) {
    
    //const std::vector<std::vector<char>>& maze;

   // mcpp::Coordinate& basePoint;



    mcpp::MinecraftConnection mc;
    std::cout << "Initialized Minecraft connection" << std::endl;
    LinkedList q;

    // Get player position (start)
    mcpp::Coordinate start = mc.getPlayerPosition();
    std::cout << "Player start position: (" << start.x << ", " << start.y << ", " << start.z << ")" << std::endl;

    // Find exit
    mcpp::Coordinate exit;
  //  std::cout << "[DEBUG] Basepoint  is (" << basePoint.x  << ", " << basePoint.y << ", " << basePoint.z << ")" << std::endl;
    bool exitFound = false;
    
    //search from basepoint x-axis to find blue carpet/exit
    for (size_t i = 0; i < maze[0].size(); ++i) {

        //search only first row of the maze
        size_t j = 0;
        //use getBlock to check for the exit block
        mcpp::Coordinate testPos(basePoint.x + i, basePoint.y, basePoint.z + j);

           
            mcpp::BlockType block = mc.getBlock(testPos);
     //       std::cout << "[DEBUG] Checking block at (" << testPos.x << ", " << testPos.y << ", " << testPos.z << "): "  << std::endl;           
            if (block == mcpp::Blocks::BLUE_CARPET) { // Adjust to unique exit block
                exit = testPos;
                exitFound = true;
                std::cout << "[DEBUG] Exit found at (" << exit.x << ", " << exit.y << ", " << exit.z << ")" << std::endl;
                q.setTailToExit(exit); // Set exit position in the queue
                // Set exit position in the queue
                
                 
            }
        }
      if (!exitFound) {
   //     std::cout << "[DEBUG] No exit found in the maze." << std::endl;
        return false;
    }
  
    // BFS setup
    
     
    
    //find the player through the maze from the exit

  
    
    // Create a visited grid to track visited coordinates
     std::vector<std::vector<bool>>             visited(maze.size(), std::vector<bool>(maze[0].size(), false));
    std::vector<std::vector<mcpp::Coordinate>>  parent(maze.size(), std::vector<mcpp::Coordinate>(maze[0].size()));
    //visited grid structure:
    // visited[z][x] = true if (x, z) has been visited

    //parent  grid structure

    //print parent grid structure
  
   /*  for (size_t z = 0; z < parent.size(); ++z) {
        for (size_t x = 0; x < parent[z].size(); ++x) {
            std::cout << "Parent[" << z << "][" << x << "] = (" 
                      << parent[z][x].x << ", " 
                      << parent[z][x].y << ", " 
                      << parent[z][x].z << ")" << std::endl;
        }
    }
        */

    std::cout << "[DEBUG] Initialized visited and parent grids" << std::endl;
    // Initialize the queue with the exit position
    

    std::cout << "[DEBUG] Initialized BFS queue with exit position: (" 
              << exit.x << ", " << exit.y << ", " << exit.z << ")" << std::endl;
 

 
 



    std::cout << "[DEBUG] Starting BFS to solve maze" << std::endl;

    
     
//new pathfinder object
    PathFinder pathFinder(mc, start, exit, basePoint, q, maze, visited, parent);
   

        mcpp::Coordinate currentPos =  start;

   //      int searchRadius = 4;
   //std::cout << "[DEBUG] Search radius set to " << searchRadius << std::endl;

    visited[currentPos.z - basePoint.z][currentPos.x - basePoint.x] = true; // Mark currentPos as visited
    parent[currentPos.z - basePoint.z][currentPos.x - basePoint.x] = currentPos; // Set parent of currentPos to itself

   // int visited_x = currentPos.x - basePoint.x; // Relative x position in the maze
   // int visited_z = currentPos.z - basePoint.z; // Relative z position in the maze

    // Debug output for visited and parent grids
   // std::cout << "[DEBUG] Visited_x = " << visited_x 
   //           << ", Visited_z = " << visited_z << std::endl;
   
    int dx[] = {0, 1, 0, -1};
    int dz[] = {1, 0, -1, 0}; // Directions: up, right, down, left
    std::string directions[] =  {"North", "East", "South", "West"};
    std::vector<mcpp::Coordinate> corners;
    //bool pathFound = false;
    int steps = 0; // Step counter for debugging
    exitFound = false; // Flag to indicate if exit is found

    // Add the starting position to the queue
     
    

   //BFS loop
   mcpp::Coordinate nextPos = currentPos; // Initialize nextPos to currentPos
      
      while (!exitFound) {
        steps++;

      //   std::cout << "[DEBUG] Processing position (" << currentPos.x << ", " << currentPos.y 
      //                << ", " << currentPos.z << ") - Step " << steps << std::endl;


        // Check if the current position is the exit    
        if (currentPos.x == exit.x && currentPos.z == exit.z) {
     //      std::cout << "[DEBUG] Exit found at (" 
      //                << currentPos.x << ", " 
       //               << currentPos.y << ", " 
       //               << currentPos.z << ")" << std::endl;
            // Set exitFound to true
            q.setHeadToExit(currentPos); // Set head to the exit position

             exitFound = true;
               // Exit the loop if exit is found   
        }

        else if (steps> 300){
      //      std::cout << "Sorry, no path, you are trapped!" << std::endl;
            return false;
        }
        else {
              

          //check if its a corner or a path
          std::vector<int> openPaths =  pathFinder.findPath(currentPos, corners);
        

      //print out from openPaths , output num and dir
   //   std::cout << "[DEBUG] Open paths from current position: ";
    //    for (const auto& i : openPaths) {
    //            std::cout << i << " (" << directions[i] << ") ";
     //       }
   //        std::cout << std::endl;

           //return 
          
        
        //for intersections, we compare which is closest to the exit
         //populate direction
         if (openPaths.size() == 2) {
            //print out the two open paths
     //       std::cout << "[DEBUG] Found two open paths : " << std::endl;
            for (const auto& i : openPaths) {
                std::cout << i << " (" << directions[i] << ") ";
            }
             

        mcpp::Coordinate nextPos1(currentPos.x + dx[openPaths[0]], currentPos.y, currentPos.z + dz[openPaths[0]]);
        mcpp::Coordinate nextPos2(currentPos.x + dx[openPaths[1]], currentPos.y, currentPos.z + dz[openPaths[1]]);


         auto distance = [](const mcpp::Coordinate& a, const mcpp::Coordinate& b) {
                int dx = a.x - b.x;
                int dy = a.y - b.y;
                int dz = a.z - b.z;
                return dx * dx + dy * dy + dz * dz; // squared distance
            };

         double dist1 = distance(nextPos1, exit);
         double dist2 = distance(nextPos2,  exit);
        
    //    std::cout << "[DEBUG] Distance to target: NextPos1=" << dist1 << ", NextPos2=" << dist2 << std::endl;
             
        if (dist1 < dist2) {
            openPaths = { openPaths[0] }; // Keep first direction

        } else {
            openPaths = { openPaths[1] }; // Keep second direction
        
           //pathFinder.buildPathInMinecraft(currentPos, openPaths); // Build path in Minecraft

        }
    }

        if (openPaths.size() == 1) {
            openPaths = { openPaths[0] }; // Keep the only open path
    //        std::cout << "[DEBUG] Only one open path found: " << openPaths[0] << " (" << directions[openPaths[0]] << ")" << std::endl;
          
        } else if (visited[(currentPos.z + dz[openPaths[0]]) - basePoint.z][(currentPos.x + dx[openPaths[0]]) - basePoint.x]) {
    //        std::cout << "[DEBUG] No open paths found, backtracking..." << std::endl;
            // Backtrack logic can be added here if needed

        }
       visited[(currentPos.z + dz[openPaths[0]]) - basePoint.z][(currentPos.x + dx[openPaths[0]]) - basePoint.x] = true;
        
        parent[(currentPos.z + dz[openPaths[0]]) - basePoint.z][(currentPos.x + dx[openPaths[0]]) - basePoint.x] = currentPos; // Set parent of next position
        
        pathFinder.findShortestPath(currentPos, openPaths); // Find shortest path from current position

      

   nextPos = mcpp::Coordinate(
    currentPos.x + dx[openPaths[0]],
    currentPos.y,
    currentPos.z + dz[openPaths[0]]
);
          
    
    
     

     currentPos = nextPos; // Update current position to next position
      
        //make GridX and GridZ relative to basePoint
  //      int gridX = currentPos.x - basePoint.x; // Relative x position in the maze
   //     int gridZ = currentPos.z - basePoint.z; // Relative z position in the maze
  /*     std::cout << "[DEBUG] Updated current position to (" 
                  << currentPos.x << ", " 
                  << currentPos.y << ", " 
                  << currentPos.z << ") - GridX: " 
                  << gridX << ", GridZ: " 
                  << gridZ << std::endl;
              
      */      


      }
      }
      
    // Build path
    // Display escape route
   // std::cout << "------------- SOLVE MAZE -------------" << std::endl;

    bool pathFound = false;
    mcpp::Coordinate previousPos = exit;

    while(!pathFound){
         if (currentPos.x == start.x && currentPos.z == start.z) {
        pathFound = true;
        //std::cout << "[DEBUG] Path found! Reached player position." << std::endl;

        q.setHeadToExit(currentPos); // Set head to the player position
        
        // Mark the final position (player position)
      //  mc.setBlock(currentPos, mcpp::Blocks::PURPLE_CARPET);

    }
    else{
        
 
         previousPos = parent[currentPos.z - basePoint.z][currentPos.x - basePoint.x];
    
          currentPos = previousPos;
     //   std::cout << "[DEBUG] Backtracking to previous position: (" 
     //             << currentPos.x << ", " 
      //            << currentPos.y << ", " 
      //            << currentPos.z << ")" << std::endl;

        //place purple carpet at previous position
        //mc.setBlock(currentPos, mcpp::Blocks::PURPLE_CARPET); // Place purple carpet at previous position
        //std::this_thread::sleep_for(std::chrono::milliseconds(500)); // Add a small delay for visibility

        //set node
        q.push(currentPos); // Add current position to the queue

        

    }

    }

    // Place lime carpet along the path
   // std::cout << "------------- PLACING LIME CARPET -------------" << std::endl;
    q.reverse(); // Reverse the queue to start from the exit

    int stepCount = 1; // Step counter 
    
    while (!q.empty()) {
        currentPos = q.pop();

        // Increment step count for each position processed

        std::cout << "Step: [" << stepCount <<"]: ("
                  << currentPos.x << ", " 
                  << currentPos.y << ", " 
                  << currentPos.z << ")" << std::endl;

   //     std::cout << "[DEBUG] Placing lime carpet at (" 
    //              << currentPos.x << ", " 
   //               << currentPos.y << ", " 
   //               << currentPos.z << ")" << std::endl;

        mc.setBlock(currentPos, mcpp::Blocks::LIME_CARPET); // Place lime carpet at current position
        std::this_thread::sleep_for(std::chrono::seconds(1));

        //remove carpet from queue
        mc.setBlock(currentPos, mcpp::Blocks::AIR); // Remove lime carpet from current position


         stepCount++;
        // Get the next position from the queue
    

    
    }

     //pushback T if successful
    solution.push_back(std::vector<char>(maze[0].size(), 'T')); // Initialize solution with 'T' for true
    

    std::cout << "[DEBUG] Maze solving completed successfully" << std::endl;
    return true;
}