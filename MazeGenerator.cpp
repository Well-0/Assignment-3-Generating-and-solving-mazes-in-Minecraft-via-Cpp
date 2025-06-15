#include "headers/MazeGenerator.h"
#include "MazeDivisibleRegion.cpp" // we should prob split into a header and impl.
#include <cstdlib>
#include <ctime>
#include <iostream>

// Maze character constants
const char WALL = 'x';
const char PASSAGE = '.';

// Mode constants. 
const int NORMAL_MODE = 0;
// const int TEST_MODE = 1; -- we're not using this for now

// Note that the steps are taken from the algo guide in the assignment specs.
// Ik it seems like spam but it helps me to implement it with the comments as
// you've seen with basicaly every other one of my submissions...

// Step 1: "Initialize the Maze: Begin by creating a rectangular area with only
// the outer boundary walls in place. The area’s interior should be completely
// open, with no dividing walls."
// I'm thinking we change the approach by returnung the result as i'm super
// averted to the idea of mutating functions like this.
void initializeMaze(std::vector<std::vector<char> >& maze, int width, int height) {
    // create rectangular area with only outer boundary walls
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                maze[i][j] = WALL; // outer boundary walls
            } else {
                maze[i][j] = PASSAGE; // interior completely open, no dividing walls
            }
        }
    }
}

// Step 2: "Divide the Area: Randomly select to place a dividing wall either horizontally or
// vertically within the area. This wall should be placed along an odd-numbered row
// or column (assume cols/rows are numbered starting from 1)"
bool divideArea(std::vector<std::vector<char> >& maze, MazeDivisibleRegion area, int mode, int& wallRow, int& wallCol, bool& isHorizontal) {
    bool canDivide = false;
    
    // Step 5: "Finalize the Maze: Continue the recursive process until the sections cannot be
    // divided any further. This is achieved when the empty space in a given area has
    // either the length or the width equal to a single cell"
    if (area.canBeDivided()) {
        // select division direction
        if (mode == NORMAL_MODE) {
            // normal mode - randomly select to place dividing wall either horizontally or vertically
            isHorizontal = rand() % 2 == 0;
        } else {
            // testing mode
            if (area.isEntireMaze(maze.size(), maze[0].size())) {
                // If current area is the entire field, as in the start of the algorithm, divide horizontally
                isHorizontal = true;
            } else {
                // If the current area was created by dividing a larger area horizontally, then choose to divide the current area vertically
                // Conversely, if the current area was created by dividing a larger area vertically, then opt to divide the current area horizontally
                isHorizontal = !area.dividedHorizontally;
            }
        }
        
        if (isHorizontal) {
            // place dividing wall horizontally on odd-numbered row (cols/rows numbered starting from 1)
            std::vector<int> validRows;
            for (int row = area.startRow + 1; row < area.endRow; row++) {
                // check if row is odd-numbered befoore marking valid
                if ((row + 1) % 2 == 1) {
                    validRows.push_back(row);
                }
            }
            
            if (!validRows.empty()) {
                if (mode == NORMAL_MODE) {
                    // normal mode - select odd row number randomly
                    wallRow = validRows[rand() % validRows.size()];
                } else {
                    // testing mode - place the dividing wall so that it splits the area into two segments of equal or nearly equal areas
                    wallRow = validRows[validRows.size() / 2];
                }
                
                // place horizontal wall
                for (int col = area.startCol + 1; col < area.endCol; col++) {
                    maze[wallRow][col] = WALL;
                }
                canDivide = true;
            }
            
        } else {
            // place dividing wall vertically on odd-numbered column (cols/rows numbered starting from 1)
            std::vector<int> validCols;
            for (int col = area.startCol + 1; col < area.endCol; col++) {
                // check if column is odd-numbered before marking valid
                if ((col + 1) % 2 == 1) {
                    validCols.push_back(col);
                }
            }
            
            if (!validCols.empty()) {
                if (mode == NORMAL_MODE) {
                    // normal mode - select odd column number randomly
                    wallCol = validCols[rand() % validCols.size()];
                } else {
                    // testing mode - place the dividing wall so that it splits the area into two segments of equal or nearly equal areas
                    wallCol = validCols[validCols.size() / 2];
                }
                
                // place vertical wall
                for (int row = area.startRow + 1; row < area.endRow; row++) {
                    maze[row][wallCol] = WALL;
                }
                canDivide = true;
            }
        }
    }
    
    return canDivide;
}

// Step 3: "Create a Passage: In the wall you’ve just placed, open up a passage by removing a
// single section of the wall. This passage should be created along an even-numbered
// row or column to maintain the maze’s structure"
void createPassage(std::vector<std::vector<char> >& maze, MazeDivisibleRegion area, int mode, int wallRow, int wallCol, bool isHorizontal) {
    if (isHorizontal) {
        // create passage in horizontal wall - remove single section along even-numbered column
        std::vector<int> validCols;
        for (int col = area.startCol + 1; col < area.endCol; col++) {
            // passage should be created along even-numbered column before marking valid
            if ((col + 1) % 2 == 0) {
                validCols.push_back(col);
            }
        }
        
        int passageCol;
        if (mode == NORMAL_MODE) { // normal mode - select even-numbered column randomly
            passageCol = validCols[rand() % validCols.size()];
        } else { // testing mode - place the passage at the block closest to the centre of the current wall
            int centerCol = (area.startCol + area.endCol) / 2;
            passageCol = validCols[0];
            for (size_t i = 0; i < validCols.size(); i++) {
                int col = validCols[i];
                // we need the absolute values because we want the smallest distance from center regardless of direction
                if (abs(col - centerCol) < abs(passageCol - centerCol)) {
                    passageCol = col;
                }
            }
        }

        // open up passage. Should this be an enum for passage and wall? I'm
        // getting confused by the dots and x's and was trying to diagnose this
        // only to find that it was the wrong char.....
        maze[wallRow][passageCol] = PASSAGE;
        
    } else {
        // create passage in vertical wall, remove single section along even-numbered row
        std::vector<int> validRows;
        for (int row = area.startRow + 1; row < area.endRow; row++) {
            // passage should be created along even-numbered row
            if ((row + 1) % 2 == 0) {
                validRows.push_back(row);
            }
        }
        
        int passageRow;
        if (mode == NORMAL_MODE) { // normal mode - select even-numbered row randomly
            passageRow = validRows[rand() % validRows.size()];
        } else { // testing mode - place the passage at the block closest to the centre of the current wall
            int centerRow = (area.startRow + area.endRow) / 2;
            passageRow = validRows[0];
            for (size_t i = 0; i < validRows.size(); i++) {
                int row = validRows[i];
                if (abs(row - centerRow) < abs(passageRow - centerRow)) {
                    passageRow = row;
                }
            }
        }
        
        // open up passage by removing single section of wall
        maze[passageRow][wallCol] = PASSAGE;
    }
}

// Step 4: "Recursive Division: Apply steps #2 and #3 to the newly created sections on either
// side of the dividing wall. Continue this process recursively, further subdividing each
// section by adding walls and passages."
void recursiveDivision(std::vector<std::vector<char> >& maze, MazeDivisibleRegion area, int mode) {
    int wallRow = -1, wallCol = -1;
    bool isHorizontal;
    
    // Step 2: try to divide the area
    if (!divideArea(maze, area, mode, wallRow, wallCol, isHorizontal)) {
        return; // cannot divide further
    }
    
    // Step 3: create passage in the wall
    createPassage(maze, area, mode, wallRow, wallCol, isHorizontal);
    
    // Step 4: apply steps 2 and 3 to newly created sections on either side of dividing wall
    if (isHorizontal) {
        // create two areas: above and below the horizontal wall
        MazeDivisibleRegion topRegion, bottomRegion;
        area.createHorizontalSubRegions(wallRow, topRegion, bottomRegion);
        
        // continue process recursively, further subdividing each section
        recursiveDivision(maze, topRegion, mode);
        recursiveDivision(maze, bottomRegion, mode);
    } else {
        // create two areas: left and right of the vertical wall
        MazeDivisibleRegion leftRegion, rightRegion;
        area.createVerticalSubRegions(wallCol, leftRegion, rightRegion);
        
        // continue process recursively, further subdividing each section
        recursiveDivision(maze, leftRegion, mode);
        recursiveDivision(maze, rightRegion, mode);
    }
}

// Step 6: "Add an entrance/exit: To complete the maze, add an entrance/exit by
// removing a random wall block from the outer walls. Ensure that the
// entrance/exit is connected to the internal passages, allowing for a clear
// path into and out of the maze. Place a mcpp::Blocks::BLUE CARPET just next to
// the exit as a marker."
// IMPORTANT NOTE: There has been some discussion abotu this on discord because
// the maze builder doesnt know where the exit is supposed to be so we evaluated
// a few options:
//       1. This function returns the maze exit cords, and saad can place the
//       carpet at those cords.
//       2. This function places a special char to represent the exit, for eg
//       3. I break this function into parts so saad can call the part that
//       finds where the actual exit is, and can place the carpet at that point.
//       This way it would work even if the maze cam e from a test or terminal input
void addEntranceExit(std::vector<std::vector<char> >& maze, int width, int height, int mode) {
    std::vector<std::pair<int, int> > possibleEntrances;
    
    // find outer wall blocks that are connected to internal passages
    for (int i = 1; i < height - 1; i++) {
        if (maze[i][1] == PASSAGE) possibleEntrances.push_back(std::make_pair(i, 0)); // left wall
        if (maze[i][width - 2] == PASSAGE) possibleEntrances.push_back(std::make_pair(i, width - 1)); // right wall
    }
    for (int j = 1; j < width - 1; j++) {
        if (maze[1][j] == PASSAGE) possibleEntrances.push_back(std::make_pair(0, j)); // top wall
        if (maze[height - 2][j] == PASSAGE) possibleEntrances.push_back(std::make_pair(height - 1, j)); // bottom wall
    }
    
    // add entrance/exit by removing random wall block from outer walls
    if (!possibleEntrances.empty()) {
        int entranceIdx;
        if (mode == NORMAL_MODE) { // normal mode - remove random wall block
            entranceIdx = rand() % possibleEntrances.size();
        } else { // testing mode - deterministic selection
            entranceIdx = 0;
        }
        
        int entranceRow = possibleEntrances[entranceIdx].first;
        int entranceCol = possibleEntrances[entranceIdx].second;
        maze[entranceRow][entranceCol] = PASSAGE; // clear path into and out of maze
    } else {
        // fallback: ensure entrance exists
        maze[1][0] = PASSAGE;
    }
}

// Validates if the maze dimensions are suitable for the Recursive Division algorithm
bool validateMazeDimensions(int width, int height) {
    if (width < 3 || height < 3) {
        std::cout << "Error: Maze dimensions too small for recursive division algorithm. Minimum size is 3x3." << std::endl;
        std::cout << "Requested: " << width << "x" << height << ", but algorithm requires at least 3x3." << std::endl;
        return false;
    }
    return true;
}

std::vector<std::vector<char> > createRandomMazeGrid(int width, int height, int mode) {
    std::vector<std::vector<char>> maze(height, std::vector<char>(width, PASSAGE));
    // I'm not super fond of how we are doing everything by mutating the maze
    // object, but alas, I don't always get my way...

    // setup random number generator  
    if (mode == NORMAL_MODE) { // normal mode - random
        srand(std::time(0)); // use time as seed. I told the person doing the checkpoints that we'd use time so sticking to it
    } else { // testing mode - deterministic value, does it need to be 1??
        srand(42);
    }

    // Step #1: Initialize the Maze
    initializeMaze(maze, width, height);

    // Start recursive division with entire area
    MazeDivisibleRegion initialRegion(0, height - 1, 0, width - 1);

    // Steps #2-#5: Recursive Division
    recursiveDivision(maze, initialRegion, mode);

    // Step #6: Add entrance/exit
    addEntranceExit(maze, width, height, mode);

    return maze;
}
