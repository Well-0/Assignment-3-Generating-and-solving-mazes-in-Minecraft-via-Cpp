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
    void setHeadToExit(const mcpp::Coordinate& exitCoord);
    void setTailToExit(const mcpp::Coordinate& exitCoord);
    void reverse();
    bool empty();
    ~LinkedList();
};

//BFS  algorithm to solve the maze
bool solveMaze(const std::vector<std::vector<char>>& maze, std::vector<std::vector<char>>& solution, 
               mcpp::Coordinate& basePoint);









#endif // MAZE_SOLVER_H