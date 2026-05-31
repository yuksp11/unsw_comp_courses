// Assignment 1 21T2 COMP1511: Minesweeper
// minesweeper.c
// This program was written by YUKTHA SRI PATHI (z5324137)
// on 27 June 2021
// Version 1.0.0 (2021-06-19): Assignment released.

#include <stdio.h>
#include <stdlib.h>

// Possible square states.
#define VISIBLE_SAFE    0
#define HIDDEN_SAFE     1
#define HIDDEN_MINE     2
//#define VISIBLE_SAFE_WITH_ADJ_MINES 3

// The size of the starting grid.
#define SIZE              8

// The possible command codes.
#define DETECT_ROW      1
#define DETECT_SQUARE   2
#define REVEAL_CROSS    3
#define GAME_MODE       4
#define FLAG_MINE       5
#define DEFUSE          6

// Add any extra #defines here.

// Place your function prototyes here.
void initialise_field(int minefield[SIZE][SIZE]);
void print_debug_minefield(int minefield[SIZE][SIZE]);
int detect_square(int row_num, int column_num, int square_size, 
                  int minefield[SIZE][SIZE], int mines);
int game_won(int minefield[SIZE][SIZE]);
void gameplay_mode(int minefield[SIZE][SIZE]);
void lost_print_brackets(int minefield[SIZE][SIZE]);
int coordinates_not_on_map (int row_num, int column_num);
int function_detect_row(int minefield[SIZE][SIZE], int gameplaymode_counter, 
                                                   int hint_counter1);
int function_detect_square(int minefield[SIZE][SIZE], int gameplaymode_counter, 
                                                      int hint_counter2);
int function_reveal_cross(int minefield[SIZE][SIZE], int lost);
void printing_in_reveal_cross(int gameplaymode_counter, int lost, 
                              int minefield[SIZE][SIZE]);
void gameplay_mode_printing_whileloop(int minefield[SIZE][SIZE], int square_size);
void gameplay_mode_printing_whileloop2(int minefield[SIZE][SIZE], int square_size, 
                                                                  int row);
void lost_print_brackets_printing_whileloop(int minefield[SIZE][SIZE], 
                                            int square_size);
void lost_print_brackets_printing_whileloop2(int minefield[SIZE][SIZE], 
                                             int square_size, int row);

//when calling a big void function in the int main(void), 
//do not return anything in the main

int main(void) {
    int minefield[SIZE][SIZE];
    int num_mines;
    int scan_loop = 0;
    int mine_row, mine_column;
    int detection_num;
    int row_num, column_num, square_num;
    int lost = 0;
    int won = 0;
    int hidden_safe_counter = 0;
    int hint_counter1 = 0;
    int hint_counter2 = 0;
    int gameplaymode_counter = 0;

    initialise_field(minefield);
    printf("Welcome to minesweeper!\n");
    printf("How many mines? ");

    // Scan in the number of pairs of mines
    scanf("%d", &num_mines);

    printf("Enter pairs:\n");

    // Scan in the pairs of mines and place them on the grid
    while (scan_loop < num_mines) {
        scanf("%d %d", &mine_row, &mine_column);
        // positive case
        if (mine_row >= 0 && mine_column >= 0 ) {
            if (mine_row < SIZE && mine_column < SIZE) {
                minefield[mine_row][mine_column] = HIDDEN_MINE;
            }
        }
        scan_loop++;
    }

    printf("Game Started\n");
    print_debug_minefield(minefield);

    // Scan in commands to play the game until the game ends.
    // A game ends when the player wins, loses, or enters EOF (Ctrl+D).
    // You should display the minefield after each command has been processed.

    int return_value = scanf("%d", &detection_num);
    //while an integer is entered, EOF would end the loop
    while (return_value == 1 && lost == 0 && won == 0) { 
        //enters this if condition during first 3 hints related to 1 & 2
        if ((detection_num == DETECT_ROW || detection_num == DETECT_SQUARE) 
                && (hint_counter1 + hint_counter2) < 3) {
            
            if (detection_num == DETECT_ROW) {
                hint_counter1 = function_detect_row(minefield, 
                                        gameplaymode_counter, hint_counter1);
                
                return_value = scanf("%d", &detection_num);
            }   
            else if (detection_num == DETECT_SQUARE) {
                hint_counter2 = function_detect_square(minefield, gameplaymode_counter, 
                                                                  hint_counter2);
                
                return_value = scanf("%d", &detection_num);
            }
        } 

        //enters this else if condition when exceeds first 3 hints related 
        //to DETECT_ROW & DETECT_SQUARE
        //hintcounter1 is incremented in the DETECT_ROW section
        //hintcounter2 is incremented in the DETECT_SQUARE section
        else if ((detection_num == DETECT_ROW || detection_num == DETECT_SQUARE) 
                 && (hint_counter1 + hint_counter2) > 2) {
            scanf("%d %d %d", &row_num, &column_num, &square_num);
            printf("Help already used\n");
            print_debug_minefield(minefield);
            return_value = scanf("%d", &detection_num);
            row_num = 0;
            column_num = 0;
            square_num = 0;
        }
        //anything related to 3-REVEAL_CROSS enters here
        else if (detection_num == REVEAL_CROSS) {
            lost = function_reveal_cross(minefield, lost);

            hidden_safe_counter = 0;
            hidden_safe_counter = game_won(minefield);
            if (hidden_safe_counter == 0) {
                printf("Game Won!\n");
                won++;
            }
            printing_in_reveal_cross(gameplaymode_counter, lost, minefield);
            if (lost == 0) {
                return_value = scanf("%d", &detection_num);   
            }     
        }
    
        //4 entered odd number of times activates gameplay mode
        //4 entered even number of times activates debug mode
        else if (detection_num == GAME_MODE) {
            gameplaymode_counter++;
            
            //if there is an even number of counts, call the debug mode
            if (gameplaymode_counter % 2 == 0) {
                printf("Debug mode activated\n");
                print_debug_minefield(minefield);
            } 
            //odd number in the gameplaymode_counter, call the gameplay_mode fucntion
            else {
                printf("Gameplay mode activated\n");
                printf("..\n");
                printf("\\/\n");
                gameplay_mode(minefield);
            }
            return_value = scanf("%d", &detection_num);
        }
    }
}
    

// Set the entire minefield to HIDDEN_SAFE.
void initialise_field(int minefield[SIZE][SIZE]) {
    int i = 0;
    while (i < SIZE) {
        int j = 0;
        while (j < SIZE) {
            minefield[i][j] = HIDDEN_SAFE;
            j++;
        }
        i++;
    }
}


// Print out the actual values of the minefield.
void print_debug_minefield(int minefield[SIZE][SIZE]) {
    int i = 0;
    while (i < SIZE) {
        int j = 0;
        while (j < SIZE) {
            printf("%d ", minefield[i][j]);
            j++;
        }
        printf("\n");
        i++;
    }
}


//DETECT SQUARE function
//count the number of mines in the square section
int detect_square(int row_num, int column_num, int square_size, 
int minefield[SIZE][SIZE], int mines) {
    int begin_row = 0;
    int begin_column = 0;
    //formula to get to the beginning square on top LHS
    int begin_square = (square_size-1)/2;
    //used in 2 while loops
    int row_loop = 0;
    int column_loop = 0;
    //the number of rows/columns being cut off
    int column_moved = 0;
    int row_moved = 0;
    //row coordinate of beginning square
    begin_row = row_num - begin_square;
    row_moved = 0;
    //will check if the row coordinate is < 0 and add till it enters the minefield
    //row_moved counts the number of rows being moved
    while (begin_row < 0) {
        begin_row++;
        row_moved++;
    }
    //will check if the row coordinate is > 7 and substracts till it enters the minefield
    //row_moved counts the number of rows being moved

    //(square_size - row_moved) to reduce the number of rows to be looped
    //begin_row < SIZE added so that when exceeded on the RHS,
    //it will be taken into consideration
    while (row_loop < (square_size - row_moved) && begin_row < SIZE) {
                    
        //column coordinate of beginning square, reset
        begin_column = column_num - begin_square;
        //reset back to original column
        column_loop = 0;
        column_moved = 0;
        //will check if the column coordinate is < 0 and add till it enters the minefield
        //column_moved counts the number of columns being moved
        while (begin_column < 0) {
            begin_column++;
            column_moved++;
        }
        //(square_size - column_moved) to reduce the number of columns to be looped
        //begin_column < SIZE added so that when exceeded on the RHS,
        //it will be taken into consideration
        while (column_loop < (square_size - column_moved) && begin_column < SIZE) {
                    
            //starting coodinates
            if (minefield[begin_row][begin_column] == HIDDEN_MINE) {
                mines++;
            }
            begin_column++;
            column_loop++;
        }
        begin_row++;    
        row_loop++;
    } 
    //reset variables
    column_loop = 0;
    row_loop = 0;
    
    return mines;
}


//a function that checks the number of hidden_safe and counts them
//this will then be used to check if the player has
//won the game 
int game_won(int minefield[SIZE][SIZE]) {
    int i = 0;
    int hidden_safe_counter = 0;
    while (i < SIZE) {
        int j = 0;
        while (j < SIZE) {
            if (minefield[i][j] == HIDDEN_SAFE) {
                hidden_safe_counter++;
            }
            j++;
        }
        i++;
    }
    return hidden_safe_counter;
}


//function that activates Gameplay Mode
void gameplay_mode(int minefield[SIZE][SIZE]) {
    int square_size = 3;

    printf("    ");
    int column_header = 0;
    while (column_header < SIZE) {
        printf("0%d ", column_header);
        column_header++;
    }
    printf("\n");
    printf("    ");
    int column_dashes = 0;
    while (column_dashes < 25) {
        printf("-");
        column_dashes++;
    }
    printf("\n");
    gameplay_mode_printing_whileloop(minefield, square_size);
    printf("    ");
    column_dashes = 0;
    while (column_dashes < 25) {
        printf("-");
        column_dashes++;
    }
    printf("\n");
}


//a function used in the gameplay_mode function 
//contains 2 while loops which print out the minefield in gameplay mode
void gameplay_mode_printing_whileloop(int minefield[SIZE][SIZE], int square_size) {
    int row = 0;
    while (row < SIZE) {
        printf("0%d |", row);
        gameplay_mode_printing_whileloop2(minefield, square_size, row);
        printf("|");
        printf("\n");
        row++;
    }
}


//a function that is called in gameplay_mode_printing_whileloop
//contains one while loop that loops the columns in the minefield
//for gameplay mode
void gameplay_mode_printing_whileloop2(int minefield[SIZE][SIZE], int square_size, 
                                                                  int row) {
    int mines = 0;

    int column = 0;
    while (column < SIZE) {
        if (minefield[row][column] == HIDDEN_SAFE 
            || minefield[row][column] == HIDDEN_MINE) {
            printf("## ");
        }
        //VISIBLE_SAFE enters "0"
        //minefield[row][column] == VISIBLE_SAFE
        else {
            if (detect_square(row, column, square_size, 
                minefield, mines) == 0) {
                printf("   ");
            }
            else {
                printf("0%d ", detect_square(row, column, square_size, 
                minefield, mines));
            }       
        }
        column++;
    }
}


//a function that prints the last minefield when the player loses
//includes brackets on the mines
//only called once in the main function when the player loses
void lost_print_brackets(int minefield[SIZE][SIZE]) {
    int square_size = 3;
    
    printf("    ");
    int column_header = 0;
    while (column_header < SIZE) {
        printf("0%d ", column_header);
        column_header++;
    }
    printf("\n");
    printf("    ");
    int column_dashes = 0;
    while (column_dashes < 25) {
        printf("-");
        column_dashes++;
    }
    printf("\n");
    lost_print_brackets_printing_whileloop(minefield, square_size);
    printf("    ");
    column_dashes = 0;
    while (column_dashes < 25) {
        printf("-");
        column_dashes++;
    }
    printf("\n");
}


//a function called in the lost_print_brackets function 
//contains 2 while loops which print out the minefield in gameplay mode 
//when the player loses, displays brackets at mines
void lost_print_brackets_printing_whileloop(int minefield[SIZE][SIZE], int square_size) {
    int row = 0;
    while (row < SIZE) {
        printf("0%d |", row);
        lost_print_brackets_printing_whileloop2(minefield, square_size, row);
        printf("|");
        printf("\n");
        row++;
    }
}


//a function that is called in lost_print_brackets_printing_whileloop
//contains one while loop that loops the columns in the minefield
//for gameplay mode when player loses
void lost_print_brackets_printing_whileloop2(int minefield[SIZE][SIZE], 
                                             int square_size, int row) {
    int mines = 0;

    int column = 0;
    while (column < SIZE) {
        // prints the hashes where there is no mine
        if (minefield[row][column] == HIDDEN_SAFE) {
            printf("## ");
        }
        //prints the () where there are mines
        else if (minefield[row][column] == HIDDEN_MINE) {
            printf("() ");
        }
        //VISIBLE_SAFE enters "0"
        //minefield[row][column] == VISIBLE_SAFE
        else {
            //printf("row_num: %d column_num")
            if (detect_square(row, column, square_size, 
                minefield, mines) == 0) {
                printf("   ");
            }
            else {
                printf("0%d ", detect_square(row, column, square_size, 
                minefield, mines));
            }       
        }
        column++;
    }
}


//function that checks if the coordinates are within the minefield
//using the entered coordinates
//returns a counter that checks if this condition is satisfied
int coordinates_not_on_map (int row_num, int column_num) {
    int check_map = 0;
    if (row_num < 0 || row_num > (SIZE - 1) 
                    || column_num < 0 || column_num > (SIZE - 1)) { 
        check_map = 1;
    } 
    return check_map;
}


//function that implements the detect row operation 
//After mines are placed, commands should be read in a loop until 
//one of three events:the game is won, lost or there is an EOF (Ctrl + D)
//The Detect Row command is specified by the integer 1,
//followed by a row number, column number,
//and a positive number of squares to check: 1 row column length
int function_detect_row(int minefield[SIZE][SIZE], int gameplaymode_counter, 
                                                    int hint_counter1) {
    int row_num, column_num, square_num;
    int mines = 0;
    int column_num_detection = 0, detect_loop = 0;

    scanf("%d %d %d", &row_num, &column_num, &square_num);
    int print_column_num = column_num;
    // failed any, come out, negative case
    if ((column_num + square_num) > SIZE || row_num < 0 || column_num < 0  
                        || row_num > (SIZE - 1) || column_num > (SIZE - 1)) {  
        printf("Coordinates not on map\n");
    }
    else {
        column_num_detection = column_num;
        mines = 0;
        detect_loop = 0;
        while (detect_loop < square_num) {
            if (minefield[row_num][column_num_detection] == HIDDEN_MINE) {
                mines++;
            }
            column_num_detection++;
            detect_loop++;
        }
        printf("There are %d mine(s) in row %d, from column %d to %d\n"
            , mines, row_num, print_column_num , 
            (square_num - 1)+print_column_num); 
        row_num = 0;
        column_num = 0;
        square_num = 0; 
        mines = 0; 
        //placing the hint_counter in the else shows that it only 
        //counts valid commands as hints
        hint_counter1++;
    }
    if (gameplaymode_counter % 2 == 0) {
        print_debug_minefield(minefield);
    } 
    //odd number in the gameplaymode_counter, call the gameplay_mode fucntion
    else {
        printf("..\n");
        printf("\\/\n");
        gameplay_mode(minefield);  
    }
    return hint_counter1;
}


//function that implements the detect square operation 
//counting the number of mines in an nxn section of the grid 
//using the Detect Square command
//The Detect Square command is specified by the number 2 
//followed by the row and column of the center of the square 
//and an odd number representing the side length: 2 row column size
int function_detect_square(int minefield[SIZE][SIZE], int gameplaymode_counter, 
                                                      int hint_counter2) {
    int mines1 = 0;
    int row_num, column_num, square_size;
    int mines = 0;

    scanf("%d %d %d", &row_num, &column_num, &square_size); 
    if (coordinates_not_on_map (row_num, column_num) == 1) {
        printf("Coordinates not on map\n");
    }
    else { 
        //cant pass something you will return
        mines1 = detect_square(row_num, column_num, square_size, 
        minefield, mines);
        printf("There are %d mine(s) in the square centered at row %d, column" 
        " %d of size %d\n", mines1, row_num, column_num , square_size);   
        hint_counter2++;
    }
    mines1 = 0;  
    
    if (gameplaymode_counter % 2 == 0) {
        print_debug_minefield(minefield);
    } 
    //odd number in the gameplaymode_counter, call the gameplay_mode fucntion
    else {
        printf("..\n");
        printf("\\/\n");
        gameplay_mode(minefield);
    }
    return hint_counter2;
}


//function that implements the reveal cross operation
//This command is used to reveal a section of the grid under certain rules
//The reveal cross command is specified by the number 3
//followed by the row and column of the center of the cross: 3 row column
int function_reveal_cross(int minefield[SIZE][SIZE], int lost) {
    int mines1 = 0;
    int row_num, column_num;
    int square_size = 3;
    int mines = 0;

    scanf("%d %d", &row_num, &column_num);
    //centre coordinates out of minefield
    if (coordinates_not_on_map (row_num, column_num) == 1) {
        printf("Coordinates not on map\n");
    }
    //chosen square is the mine
    else if (minefield[row_num][column_num] == HIDDEN_MINE) {
        printf("Game over\n");
        lost++;
    }
    //when chosen square is not the mine
    else {
        minefield[row_num][column_num] = VISIBLE_SAFE;
        if ((row_num - 1) >= 0 && (row_num - 1) < SIZE && 
            (minefield[row_num - 1][column_num] == HIDDEN_SAFE)) {
            mines1 = detect_square(row_num - 1, column_num, square_size, 
            minefield, mines);
            if (mines1 == 0) {
                minefield[row_num - 1][column_num] = VISIBLE_SAFE;
            }
        }
        mines1 = 0;
        if ((row_num + 1) >= 0 && (row_num + 1) < SIZE && 
            (minefield[row_num + 1][column_num] == HIDDEN_SAFE)) {
            mines1 = detect_square(row_num + 1, column_num, square_size, 
            minefield, mines);
            if (mines1 == 0) {
                minefield[row_num + 1][column_num] = VISIBLE_SAFE;
            }
        }
        mines1 = 0;
        if ((column_num - 1) >= 0 && (column_num - 1) < SIZE && 
            (minefield[row_num][column_num - 1] == HIDDEN_SAFE)) {
            mines1 = detect_square(row_num, column_num - 1, square_size, 
            minefield, mines);
            if (mines1 == 0) {
                minefield[row_num][column_num - 1] = VISIBLE_SAFE;
            }
        }
        mines1 = 0;
        if ((column_num + 1) >= 0 && (column_num + 1) < SIZE && 
            (minefield[row_num][column_num + 1] == HIDDEN_SAFE)) {
            mines1 = detect_square(row_num, column_num + 1, square_size,
            minefield, mines);
            if (mines1 == 0) {
                minefield[row_num][column_num + 1] = VISIBLE_SAFE;
            }
        }
        mines1 = 0;  
    }
    return lost;
}


//function that prints the minefields under the reveal cross section of the main function
//prints both debug and gameplay mode
void printing_in_reveal_cross(int gameplaymode_counter, int lost, 
                              int minefield[SIZE][SIZE]) {
    //even number of entries of "4"
    if (gameplaymode_counter % 2 == 0) {
        print_debug_minefield(minefield);
    }
    //odd number in the gameplaymode_counter, call the gameplay_mode fucntion
    else {
        if (lost == 0) {
            printf("..\n");
            printf("\\/\n");
            gameplay_mode(minefield);
        } else {
            printf("xx\n");
            printf("/\\\n");
            lost_print_brackets(minefield);
        }       
    }
}