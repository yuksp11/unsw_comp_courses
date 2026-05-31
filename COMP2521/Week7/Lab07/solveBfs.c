// BFS maze solver

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Cell.h"
#include "matrix.h"
#include "Maze.h"
#include "Queue.h"

// header for helper function
static bool cellVisited(Cell c, bool **visited);

bool solve(Maze m) {
    
    int height = MazeHeight(m);
    int width = MazeWidth(m);

    // create visited matrix:
    // matrix of booleans correspnding to whether each 
    // cell has been visited or not
    bool **visited = createBoolMatrix(height, width);
    // create predecessor matrix:
    // matrix of all the cells in the maze
    Cell **predecessor = createCellMatrix(height, width);
    // create queue
    Queue newQueue = QueueNew();

    // Maze initialisation
    Cell start = MazeGetStart(m);
    Cell curr = start;
    // setting the initial starting cell with coordinates
    // [curr.row][curr.col] to be visited = true
    visited[curr.row][curr.col] = true;
    // predecessor inital coordinates are respective of the start cell
    predecessor[curr.row][curr.col] = start;
    // setting no exit found first
    bool exitFound = false;

    // four adjacent neighbour cells being initialised
    Cell left = curr;
    Cell right = curr;
    Cell up = curr;
    Cell down = curr;

    // enqueue by queuing the starting cell in the newQueue
    QueueEnqueue(newQueue, curr);

    // while the queue is not empty, dequeue the current cell
    while (!QueueIsEmpty(newQueue)) {
        curr = QueueDequeue(newQueue);

        // neighbours refer to the four adjacent cells to curr
        // 1. check whether there are neighbours (wall != neighbour)
        // 2. get the neighbour
        // 3. queue the valid neighbour cells
        // 4. mark visited cells as visited
        // 5. if exit is found, stop

        // 1. & 2. : checking if the neighbour cells are in the maze 
        // boundary and get them

        // --- ROW:substract 1 from row coordinate = shift left
        // min limit is = 0
        if (curr.row - 1 >= 0) {
            left = curr;
            left.row = curr.row - 1;
        }
        // --- ROW:add 1 to row coordinate = shift right
        // max limit is < width
        if (curr.row + 1 < width) {
            right = curr;
            right.row = curr.row + 1;
        }
        // | COLUMN
        // | substract 1 from column coordinate = shift up
        // | min limit is = 0
        if (curr.col - 1 >= 0) {
            up = curr;
            up.col = curr.col - 1;
        }
        // | COLUMN
        // | add 1 to column coordinate = shift down
        // | min limit is < height
        if (curr.col + 1 >= 0) {
            down = curr;
            down.col = curr.col + 1;
        }

        // 3. & 4. & 5. 
        // if exit is found, leave the while loop 
        // else: continue to queue the neighbours
        if (MazeVisit(m, curr)) {
            exitFound = true;
            break;
        }
        // if the cell has not been visited and is not a wall, enqueue it
        else {
            if (!cellVisited(left, visited) && !MazeIsWall(m, left)) {
                QueueEnqueue(newQueue, left);
                // setting that cell as visited now
                visited[left.row][left.col] = true;
                // current cell is now set using the predecessor which contains
                // all the coordinates of the cells in the maze
                predecessor[left.row][left.col] = curr;
            }
            if (!cellVisited(right, visited) && !MazeIsWall(m, right)) {
                QueueEnqueue(newQueue, right);
                visited[right.row][right.col] = true;
                predecessor[right.row][right.col] = curr;
            }
            if (!cellVisited(up, visited) && !MazeIsWall(m, up)) {
                QueueEnqueue(newQueue, up);
                visited[up.row][up.col] = true;
                predecessor[up.row][up.col] = curr;
            }
            if (!cellVisited(down, visited) && !MazeIsWall(m, down)) {
                QueueEnqueue(newQueue, down);
                visited[down.row][down.col] = true;
                predecessor[down.row][down.col] = curr;
            }
            
        }

    }
    QueueFree(newQueue);

    // shortest path taken from the start to exit cell
    Cell goldenPath = curr;
    // use the cell coordinates in the predecessor matrix to find the goldenPath 
    if (exitFound) {
        MazeMarkPath(m, curr);
        // when moving away from the starting point
        while ((goldenPath.row != start.row) || (goldenPath.col != start.col)) {
            // printf("%d %d \n", goldenPath.row, goldenPath.col);
            goldenPath = predecessor[curr.row][curr.col];
            MazeMarkPath(m, goldenPath);
            // setting new curr and looping to move forward creating the shortest path
            curr = goldenPath;
        }
    }
    MazeMarkPath(m, start);
    freeBoolMatrix(visited);
    freeCellMatrix(predecessor);
    return exitFound;
}

// helper function
// passes in the cell and the matrix of booleans
// returns the respective boolean for that cell passed in
// true if the cell has been visited and false otherwise

static bool cellVisited(Cell c, bool **visited) {
    return visited[c.row][c.col];
}