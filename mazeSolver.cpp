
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
// Node constructor
 
Node::Node(mcpp::Coordinate c) : coord(c), next(nullptr) {
    std::cout << "[DEBUG] Created node at (" << c.x << ", " << c.y << ", " << c.z << ")" << std::endl;
}

// LinkedList methods
LinkedList::LinkedList() : head(nullptr), tail(nullptr) {
    std::cout << "[DEBUG] Initialized empty LinkedList" << std::endl;
}

// Push method to add coordinate after the head
void LinkedList::push(mcpp::Coordinate c) {
  if (!head) {
        push(c);  // If list is empty, just use push
        return;
    }
    
    Node* newNode = new Node(c);
    //set the new node's next to the current head's next
    newNode->next = head->next;
    //set the head's next to the new node
    head->next = newNode;
    

   

    
    std::cout << "[DEBUG] Inserted after head: (" << c.x << ", " << c.y << ", " << c.z << ")" << std::endl;
}

// Pop method to remove and return the front coordinate
mcpp::Coordinate LinkedList::pop() {
    if (!head) {
        std::cout << "[DEBUG] Pop from empty list, returning (0, 0, 0)" << std::endl;
        return mcpp::Coordinate(0, 0, 0);
    }
    Node* temp = head;
    mcpp::Coordinate result = temp->coord;
    head = head->next;
    if (!head) tail = nullptr;
    delete temp;
    std::cout << "[DEBUG] Popped coordinate (" << result.x << ", " << result.y << ", " << result.z << ")" << std::endl;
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
    }
}

bool LinkedList::empty() {
    bool isEmpty = head == nullptr;
    std::cout << "[DEBUG] Checked if list is empty: " << (isEmpty ? "true" : "false") << std::endl;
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
    
    std::cout << "[DEBUG] Reversed the linked list" << std::endl;
}

LinkedList::~LinkedList() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    std::cout << "[DEBUG] Destroyed LinkedList" << std::endl;
}

  LinkedList q;

bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution, 
               mcpp::Coordinate& basePoint) {
    mcpp::MinecraftConnection mc;
    std::cout << "[DEBUG] Initialized Minecraft connection" << std::endl;

    // Get player position (start)
    mcpp::Coordinate start = mc.getPlayerTilePosition();
    std::cout << "[DEBUG] Player start position: (" << start.x << ", " << start.y << ", " << start.z << ")" << std::endl;

    // Find exit
    mcpp::Coordinate exit;
    std::cout << "[DEBUG] Basepoint  is (" << basePoint.x  << ", " << basePoint.y << ", " << basePoint.z << ")" << std::endl;
    bool exitFound = false;
    
    //search from basepoint x-axis to find blue carpet/exit
    for (size_t i = 0; i < maze[0].size(); ++i) {

        //search only first row of the maze
        size_t j = 0;
        //use getBlock to check for the exit block
        mcpp::Coordinate testPos(basePoint.x + i, basePoint.y, basePoint.z + j);

           
            mcpp::BlockType block = mc.getBlock(testPos);
            std::cout << "[DEBUG] Checking block at (" << testPos.x << ", " << testPos.y << ", " << testPos.z << "): "  << std::endl;           
            if (block == mcpp::Blocks::BLUE_CARPET) { // Adjust to unique exit block
                exit = testPos;
                exitFound = true;
                std::cout << "[DEBUG] Exit found at (" << exit.x << ", " << exit.y << ", " << exit.z << ")" << std::endl;
                 
            }
        }
      if (!exitFound) {
        std::cout << "[DEBUG] No exit found in the maze." << std::endl;
        return false;
    }
  
    // BFS setup
    std::cout << "[DEBUG] Starting BFS to solve maze" << std::endl;
    mcpp::Coordinate current = exit; // Start from the exit
    
    //find the player through the maze from the exit

    int searchRadius = 1;
    std::cout << "[DEBUG] Search radius set to " << searchRadius << std::endl;
    
    // Create a visited grid to track visited coordinates
     std::vector<std::vector<bool>>             visited(maze.size(), std::vector<bool>(maze[0].size(), false));
    std::vector<std::vector<mcpp::Coordinate>>  parent(maze.size(), std::vector<mcpp::Coordinate>(maze[0].size()));
    //visited grid structure:
    // visited[z][x] = true if (x, z) has been visited

    //parent  grid structure
    //parent[z][x] = coordinate of the parent node for (x, z)

    
    std::cout << "[DEBUG] Initialized visited and parent grids" << std::endl;
    // Initialize the queue with the exit position
    q.setHeadToExit(exit);

    std::cout << "[DEBUG] Initialized BFS queue with exit position: (" 
              << exit.x << ", " << exit.y << ", " << exit.z << ")" << std::endl;
    visited[exit.z - basePoint.z][exit.x - basePoint.x] = true; // Mark exit as visited
    parent[exit.z - basePoint.z][exit.x - basePoint.x] = exit; // Set parent of exit to itself

    int visited_x = exit.x - basePoint.x; // Relative x position in the maze
    int visited_z = exit.z - basePoint.z; // Relative z position in the maze

     int dx[] = {0, 1, 0, -1};
    int dz[] = {1, 0, -1, 0}; // Directions: up, right, down, left
    bool playerFound = false;
    int steps = 0; // Step counter for debugging
    // BFS loop:
    for (int i = 0; i < 4; ++i) {
   
    
    // Bounds check for visited grid
        if (visited_x < 0 || visited_x >= visited[0].size() || visited_z < 0 || visited_z >= visited.size()) {
            std::cout << "[DEBUG] Neighbor out of bounds" << std::endl;
         
        }
        
        if (visited[visited_z][visited_x]) {
            std::cout << "[DEBUG] Neighbor already visited" << std::endl;
           
        }
        
        mcpp::Coordinate next(current.x + dx[i], current.y, current.z + dz[i]); //goes right, left, up, down

        // Check the block type at this position
             mcpp::BlockType block = mc.getBlock(next);
       
        std::cout << "[DEBUG] Block at (" << next.x << ", " << next.y << ", " << next.z << "): " 
                << ( block == mcpp::Blocks::ACACIA_WOOD_PLANK ? "WALL" : "PATH") << std::endl;
        
        // If it's not a wall block, add to queue
        if (block != mcpp::Blocks::ACACIA_WOOD_PLANK) {
            q.push(next);
            visited[visited_z][visited_x] = true; // Mark as visited
            parent[visited_z][visited_x] = current; // Set parent to current
            std::cout << "[DEBUG] Added to queue: (" << next.x << ", " << next.y << ", " << next.z << ")" << std::endl;
            
            // If this is the player position, we've found a path
            if (next.x == start.x && next.z == start.z) {
                playerFound = true;

                q.setTailToExit(next); // Set tail to player position


                std::cout << "[DEBUG] Player found at (" << next.x << ", " << next.y << ", " << next.z << ")" << std::endl;
                
            }
        }
        steps++;
    }
    


   
 

    // Build path
    
    q.reverse(); // Reverse the queue to get path from start to exit

 
  mcpp::Coordinate currentPos = q.pop(); 

   
    // Display escape route
    std::cout << "------------- SOLVE MAZE -------------" << std::endl;


    for (size_t i = 0; i < steps; ++i) {

         // get the first coordinate from the queue
    std::cout << "[DEBUG] Starting path reconstruction from exit to start" << std::endl;

        if (currentPos.x == start.x && currentPos.z == start.z) {
            std::cout << "[DEBUG] Reached start position at (" 
                      << currentPos.x << ", " 
                      << currentPos.y << ", " 
                      << currentPos.z << ")" << std::endl;
           
        }

        std::cout << "[DEBUG] Current position: (" 
                  << currentPos.x << ", " 
                  << currentPos.y << ", " 
                  << currentPos.z << ")" << std::endl;

        std::cout << "[DEBUG] Placing lime carpet at (" 
                  << currentPos.x << ", " 
                  << currentPos.y << ", " 
                  << currentPos.z << ")" << std::endl;

        mc.setBlock(currentPos, mcpp::Blocks::LIME_CARPET); // Place lime carpet at current position
        std::this_thread::sleep_for(std::chrono::seconds(1));

        
        // Get the next position from the queue
        currentPos = q.pop();


    
    }

    // Update solution grid
     

    std::cout << "[DEBUG] Maze solving completed successfully" << std::endl;
    return true;
}
// 2. Implement a function to solve the maze automatically (e.g., using BFS or DFS).
//    - Function signature: bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution);

// 3. Implement a function to display the solution path or escape route.

// 4. Integrate the solver into the menu (option 2 in "Solve Maze").

// 5. (Optional) Implement manual solving mode (option 1 in "Solve Maze").


// 6. Add error handling for unsolvable mazes.

// 7. (Optional) Add visualization of the solution in Minecraft.
