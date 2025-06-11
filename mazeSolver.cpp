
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

void LinkedList::push(mcpp::Coordinate c) {
    Node* newNode = new Node(c);
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
    std::cout << "[DEBUG] Pushed coordinate (" << c.x << ", " << c.y << ", " << c.z << ")" << std::endl;
}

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

bool LinkedList::empty() {
    bool isEmpty = head == nullptr;
    std::cout << "[DEBUG] Checked if list is empty: " << (isEmpty ? "true" : "false") << std::endl;
    return isEmpty;
}

LinkedList::~LinkedList() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    std::cout << "[DEBUG] Destroyed LinkedList" << std::endl;
}

bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution, 
               mcpp::Coordinate& basePoint) {
    mcpp::MinecraftConnection mc;
    std::cout << "[DEBUG] Initialized Minecraft connection" << std::endl;

    // Get player position (start)
    mcpp::Coordinate start = mc.getPlayerTilePosition();
    std::cout << "[DEBUG] Player start position: (" << start.x << ", " << start.y << ", " << start.z << ")" << std::endl;

    // Find exit
    mcpp::Coordinate exit = start;
    std::cout << "[DEBUG] Basepoint  is (" << basePoint.x  << ", " << basePoint.y << ", " << basePoint.z << ")" << std::endl;
    bool exitFound = false;
    int searchRadius = 50;

    std::cout << "[DEBUG] Searching for exit within radius " << searchRadius << std::endl;
    for (int dz = -searchRadius; dz <= searchRadius && !exitFound; ++dz) {
        for (int dx = -searchRadius; dx <= searchRadius && !exitFound; ++dx) {
            mcpp::Coordinate testPos(start.x + dx, start.y, start.z + dz);
            mcpp::BlockType block = mc.getBlock(testPos);
            std::cout << "[DEBUG] Checking block at (" << testPos.x << ", " << testPos.y << ", " << testPos.z << "): " 
                      << (block == mcpp::Blocks::GOLD_BLOCK ? "GOLD_BLOCK" : block == mcpp::Blocks::STONE ? "STONE" : "OTHER") 
                      << std::endl;
            if (block == mcpp::Blocks::GOLD_BLOCK) { // Adjust to unique exit block
                exit = testPos;
                exitFound = true;
                std::cout << "[DEBUG] Exit found at (" << exit.x << ", " << exit.y << ", " << exit.z << ")" << std::endl;
            }
        }
    }
    if (!exitFound) {
        std::cout << "[DEBUG] Exit not found in search radius." << std::endl;
        return false;
    }

    // BFS setup
    LinkedList q;
    std::vector<std::vector<bool>> visited(searchRadius * 2 + 1, std::vector<bool>(searchRadius * 2 + 1, false));
    std::vector<std::vector<mcpp::Coordinate>> parent(searchRadius * 2 + 1, std::vector<mcpp::Coordinate>(searchRadius * 2 + 1));
    q.push(start);
    visited[start.z - (start.z - searchRadius)][start.x - (start.x - searchRadius)] = true;
    std::cout << "[DEBUG] BFS setup complete, starting at (" << start.x << ", " << start.y << ", " << start.z << ")" << std::endl;

    // Directions: up, right, down, left
    int dx[] = {0, 1, 0, -1};
    int dz[] = {-1, 0, 1, 0};
    bool found = false;
    int steps = 0;

    // BFS with linked list
    while (!q.empty() && !found) {
        mcpp::Coordinate current = q.pop();
        steps++;
        std::cout << "[DEBUG] Step " << steps << ": Exploring (" << current.x << ", " << current.y << ", " << current.z << ")" << std::endl;
        if (steps > 10000) {
            std::cout << "[DEBUG] Too many steps (" << steps << "), likely infinite loop." << std::endl;
            return false;
        }
        if (current.x == exit.x && current.z == exit.z) {
            found = true;
            std::cout << "[DEBUG] Exit reached at (" << current.x << ", " << current.y << ", " << current.z << ")" << std::endl;
            break;
        }
        for (int i = 0; i < 4; ++i) {
            mcpp::Coordinate next(current.x + dx[i], current.y, current.z + dz[i]);
            int vz = next.z - (start.z - searchRadius);
            int vx = next.x - (start.x - searchRadius);
            std::cout << "[DEBUG] Checking neighbor (" << next.x << ", " << next.y << ", " << next.z << ")" << std::endl;
            if (vx < 0 || vx >= searchRadius * 2 + 1 || vz < 0 || vz >= searchRadius * 2 + 1) {
                std::cout << "[DEBUG] Neighbor out of bounds" << std::endl;
                continue;
            }
            if (visited[vz][vx]) {
                std::cout << "[DEBUG] Neighbor already visited" << std::endl;
                continue;
            }
            mcpp::BlockType block = mc.getBlock(next);
            std::cout << "[DEBUG] Block at (" << next.x << ", " << next.y << ", " << next.z << "): " 
                      << (block == mcpp::Blocks::STONE ? "STONE" : "PASSABLE") << std::endl;
            if (block != mcpp::Blocks::STONE) {
                q.push(next);
                visited[vz][vx] = true;
                parent[vz][vx] = current;
                std::cout << "[DEBUG] Added to queue: (" << next.x << ", " << next.y << ", " << next.z << ")" << std::endl;
            }
        }
    }

    if (!found) {
        std::cout << "[DEBUG] No path to exit found." << std::endl;
        return false;
    }

    // Build path
    std::vector<mcpp::Coordinate> path;
    mcpp::Coordinate current = exit;
    while (!(current.x == start.x && current.z == start.z)) {
        path.push_back(current);
        int vz = current.z - (start.z - searchRadius);
        int vx = current.x - (start.x - searchRadius);
        std::cout << "[DEBUG] Backtracking to (" << current.x << ", " << current.y << ", " << current.z << ")" << std::endl;
        current = parent[vz][vx];
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    std::cout << "[DEBUG] Path constructed, length: " << path.size() << std::endl;

    // Display escape route
    std::cout << "------------- SOLVE MAZE -------------" << std::endl;
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << "Step[" << i + 1 << "]: (" << path[i].x << ", " << path[i].y << ", " << path[i].z << ")" << std::endl;
        std::cout << "[DEBUG] Placing LIME_CARPET at (" << path[i].x << ", " << path[i].y << ", " << path[i].z << ")" << std::endl;
        mc.setBlock(path[i], mcpp::Blocks::LIME_CARPET);
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if (i > 0) {
            std::cout << "[DEBUG] Removing block at (" << path[i - 1].x << ", " << path[i - 1].y << ", " << path[i - 1].z << ")" << std::endl;
            mc.setBlock(path[i - 1], mcpp::Blocks::AIR);
        }
    }
    std::cout << "[DEBUG] Clearing final block at (" << path.back().x << ", " << path.back().y << ", " << path.back().z << ")" << std::endl;
    mc.setBlock(path.back(), mcpp::Blocks::AIR);

    // Update solution grid
    solution = maze;
    for (const auto& pos : path) {
        size_t z = pos.z - start.z;
        size_t x = pos.x - start.x;
        std::cout << "[DEBUG] Marking solution grid at relative (" << x << ", " << z << ")" << std::endl;
        if (z >= 0 && z < solution.size() && x >= 0 && x < solution[0].size()) {
            solution[z][x] = 'P';
        }
    }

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
