// DFS maze solver

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Cell.h"
#include "matrix.h"
#include "Maze.h"
#include "Stack.h"

// header for helper function
static bool cellVisited(Cell c, bool **visited);
static void goldenPath(Maze m, Cell **predecessor, Cell end, Cell start);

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
    // create stack
    Stack newStack = StackNew();

    // Maze initialisation
    Cell start = MazeGetStart(m);
    // Cell curr = start;
    // setting the initial starting cell with coordinates
    // [curr.row][curr.col] to be visited = true
    // visited[curr.row][curr.col] = true;
    // predecessor inital coordinates are respective of the start cell
    // predecessor[curr.row][curr.col] = start;
    // setting no exit found first
    bool exitFound = false;

    /*
    // four adjacent neighbour cells being initialised
    Cell left = curr;
    Cell right = curr;
    Cell up = curr;
    Cell down = curr;
    */
    // add tp stack by pushing the starting cell in the newStack
    StackPush(newStack, start);

    // while the stack is not empty, remove(pop) the current cell
    while (!StackIsEmpty(newStack)) {
        Cell curr = StackPop(newStack);

        // neighbours refer to the four adjacent cells to curr
        // 1. check whether there are neighbours (wall != neighbour)
        // 2. get the neighbour
        // 3. pop the valid neighbour cells into the stack
        // 4. mark visited cells as visited
        // 5. if exit is found, stop

        // 1. & 2. : checking if the neighbour cells are in the maze 
        // boundary and get them

        // 3. & 4. & 5. 
        // if exit is found, leave the while loop 
        // else: continue to pop the neighbours into the stack
        exitFound = MazeVisit(m, curr);
        if (exitFound == true) {
            goldenPath(m, predecessor, curr, start);
            freeBoolMatrix(visited);
            freeCellMatrix(predecessor);
            return exitFound;
        }
        // if the cell has not been visited and is not a wall, push it to the stack
        else if (visited[curr.row][curr.col] == false) {
            visited[curr.row][curr.col] = true;
            // four adjacent neighbour cells being initialised
            Cell left = curr;
            Cell right = curr;
            Cell up = curr;
            Cell down = curr;
            // | COLUMN
            // | add 1 to column coordinate = shift down
            // | min limit is < height
            if (curr.col + 1 >= 0) {
                // down = curr;
                down.col = curr.col + 1;
                if (!cellVisited(down, visited) && !MazeIsWall(m, down)) {
                    //visited[down.row][down.col] = true;
                    StackPush(newStack, down);
                    
                    predecessor[down.row][down.col] = curr;
                }
            }

            // --- ROW:substract 1 from row coordinate = shift left
            // min limit is = 0
            if (curr.row - 1 >= 0) {
                // left = curr;
                left.row = curr.row - 1;
                if (!cellVisited(left, visited) && !MazeIsWall(m, left)) {
                    // setting that cell as visited now
                    //visited[left.row][left.col] = true;
                    StackPush(newStack, left);
                    
                    // current cell is now set using the predecessor which contains
                    // all the coordinates of the cells in the maze
                    predecessor[left.row][left.col] = curr;
                }
            }
            
            // --- ROW:add 1 to row coordinate = shift right
            // max limit is < width
            if (curr.row + 1 < width) {
                // right = curr;
                right.row = curr.row + 1;

                if (!cellVisited(right, visited) && !MazeIsWall(m, right)) {
                    //visited[right.row][right.col] = true;
                    StackPush(newStack, right);
                    
                    predecessor[right.row][right.col] = curr;
                
                }
            }
            // | COLUMN
            // | substract 1 from column coordinate = shift up
            // | min limit is = 0
            if (curr.col - 1 >= 0) {
                // up = curr;
                up.col = curr.col - 1;
                up.row = curr.row;
                if (!cellVisited(up, visited) && !MazeIsWall(m, up)) {
                    //visited[up.row][up.col] = true;
                    StackPush(newStack, up);
                    
                    predecessor[up.row][up.col] = curr;
                }
            }
            
        }

    }
    StackFree(newStack);


    
    /*
    // shortest path taken from the start to exit cell
    Cell goldenPath;
    // use the cell coordinates in the predecessor matrix to find the goldenPath 
    if (exitFound) {
        MazeMarkPath(m, curr);
        // when moving away from the starting point
        while ((curr.row != start.row) || (curr.col != start.col)) {

            goldenPath = predecessor[curr.row][curr.col];
            MazeMarkPath(m, goldenPath);
            // setting new curr and looping to move forward creating the shortest path
            curr = goldenPath;
        }
    }
    */
    // MazeMarkPath(m, start);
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


static void goldenPath(Maze m, Cell **predecessor, Cell end, Cell start) {
    while ((end.row != start.row) || (end.col != start.col)) {
        MazeMarkPath(m, end);
        end = predecessor[end.row][end.col];
        printf("%d %d \n", end.row, end.col);
    }
    Cell endMark = {end.row, end.col};
    MazeMarkPath(m, endMark);
    MazeMarkPath(m, start);
    
}
