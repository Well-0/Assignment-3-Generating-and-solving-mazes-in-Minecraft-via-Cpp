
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
    //int mazeWidth = maze[0].size();

    //srand within maze dimensions
    std::srand(static_cast<unsigned int>(std::time(nullptr))); // Seed the random number generator
 

    // Calculate the coordinates to teleport the player to the entrance of the maze
    mcpp::Coordinate currentPos = mc.getPlayerTilePosition();
     std::cout << "[TESTMODE]: Current player position: (" 
              << currentPos.x << ", " 
              << currentPos.y << ", " 
              << currentPos.z << ")" << std::endl;


// search last row of the maze to find the entrance

    for (int j = mazeHeight - 1; j >= 0; --j) {
        if (maze[mazeHeight - 1][j] == '.') { // Check the last row
            currentPos.z = mazeHeight - 1; // Set Z to the last row
            currentPos.x = j; // Set X to the column where the entrance is found
            std::cout << "[TESTMODE]: Found entrance at: (" 
                      << currentPos.x << ", " 
                      << currentPos.y << ", " 
                      << currentPos.z << ")" << std::endl;
           
    }
       
  
    
}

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
Node::Node(mcpp::Coordinate c) : coord(c), next(nullptr) {}

// LinkedList methods
LinkedList::LinkedList() : head(nullptr), tail(nullptr) {}

void LinkedList::push(mcpp::Coordinate c) {
    Node* newNode = new Node(c);
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}
    
 mcpp::Coordinate LinkedList::pop() {
    if (!head) return mcpp::Coordinate(0, 0, 0);
    Node* temp = head;
    mcpp::Coordinate result = temp->coord;
    head = head->next;
    if (!head) tail = nullptr;
    delete temp;
    return result;
}

bool LinkedList::empty() {
    return head == nullptr;
}

LinkedList::~LinkedList() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution) {
    mcpp::MinecraftConnection mc;
    
    // Get player position (start)
    mcpp::Coordinate start = mc.getPlayerTilePosition();
    
    // Find exit (placeholder: adjust for your exit detection)
    mcpp::Coordinate exit = start;
    bool exitFound = false;
    int searchRadius = 50;
    for (int dz = -searchRadius; dz <= searchRadius && !exitFound; ++dz) {
        for (int dx = -searchRadius; dx <= searchRadius && !exitFound; ++dx) {
            mcpp::Coordinate testPos(start.x + dx, start.y, start.z + dz);
            if (mc.getBlock(testPos) == mcpp::Blocks::AIR) { // Adjust for exit block
                exit = testPos;
                exitFound = true;
            }
        }
    }
    if (!exitFound) {
        std::cout << "Exit not found in search radius." << std::endl;
        return false;
    }

    // BFS setup
    LinkedList q;
    std::vector<std::vector<bool>> visited(searchRadius * 2 + 1, std::vector<bool>(searchRadius * 2 + 1, false));
    std::vector<std::vector<mcpp::Coordinate>> parent(searchRadius * 2 + 1, std::vector<mcpp::Coordinate>(searchRadius * 2 + 1));
    q.push(start);
    visited[start.z - (start.z - searchRadius)][start.x - (start.x - searchRadius)] = true;

    // Directions: up, right, down, left
    int dx[] = {0, 1, 0, -1};
    int dz[] = {-1, 0, 1, 0};
    bool found = false;

    // BFS with linked list
    while (!q.empty() && !found) {
        mcpp::Coordinate current = q.pop();
        if (current.x == exit.x && current.z == exit.z) {
            found = true;
            break;
        }

        for (int i = 0; i < 4; ++i) {
            mcpp::Coordinate next(current.x + dx[i], current.y, current.z + dz[i]);
            int vz = next.z - (start.z - searchRadius);
            int vx = next.x - (start.x - searchRadius);

            if (vx < 0 || vx >= searchRadius * 2 + 1 || vz < 0 || vz >= searchRadius * 2 + 1) continue;
            if (visited[vz][vx]) continue;

            if (mc.getBlock(next) != mcpp::Blocks::STONE) { // Adjust for wall block
                q.push(next);
                visited[vz][vx] = true;
                parent[vz][vx] = current;
            }
        }
    }

    if (!found) {
        std::cout << "No path to exit found." << std::endl;
        return false;
    }

    // Backtrack to build path
    std::vector<mcpp::Coordinate> path;
    mcpp::Coordinate current = exit;
    while (!(current.x == start.x && current.z == start.z)) {
        path.push_back(current);
        int vz = current.z - (start.z - searchRadius);
        int vx = current.x - (start.x - searchRadius);
        current = parent[vz][vx];
    }
    path.push_back(start);
    std::reverse(path.begin(), path.end());

    // Display escape route
    std::cout << "------------- SOLVE MAZE -------------" << std::endl;
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << "Step[" << i + 1 << "]: (" << path[i].x << ", " << path[i].y << ", " << path[i].z << ")" << std::endl;
        mc.setBlock(path[i], mcpp::Blocks::LIME_CARPET);
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if (i > 0) {
            mc.setBlock(path[i - 1], mcpp::Blocks::AIR); // Adjust to original block
        }
    }
    mc.setBlock(path.back(), mcpp::Blocks::AIR); // Clear last block

    // Update solution grid
    solution = maze;
    for (const auto& pos : path) {
        size_t z = pos.z - start.z;
        size_t x = pos.x - start.x;
        if (z >= 0 && z < solution.size() && x >= 0 && x < solution[0].size()) {
            solution[z][x] = 'P'; // Mark path
        }
    }

    return true;
}
// 2. Implement a function to solve the maze automatically (e.g., using BFS or DFS).
//    - Function signature: bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution);

// 3. Implement a function to display the solution path or escape route.

// 4. Integrate the solver into the menu (option 2 in "Solve Maze").

// 5. (Optional) Implement manual solving mode (option 1 in "Solve Maze").


// 6. Add error handling for unsolvable mazes.

// 7. (Optional) Add visualization of the solution in Minecraft.
