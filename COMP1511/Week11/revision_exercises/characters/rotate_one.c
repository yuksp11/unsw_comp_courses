// Rotate a character by one -- i.e. turn 'a' to 'b', 'b' to 'c', ...
// 'z' to 'a'.
// Created by Yuktha (z5324137)

#include <stdio.h>
#include <stdlib.h>

#define SHIFT 1

int rotateOne(int c);

// DO NOT CHANGE THIS MAIN FUNCTION
int main(int argc, char *argv[]) {

    // Scan in the first character.
    int c = getchar();

    // Loop until there are no more characters to scan.
    while (c != EOF) {
        // Print the character, "rotated" once.
        putchar(rotateOne(c));

        // Get the next character.
        c = getchar();
    }

    return 0;
}
// END OF MAIN FUNCTION

// "Rotate" the letter by one, i.e. change 'a' to 'b', 'b' to 'c',
// 'z' to 'a'.
int rotateOne(int c) {
    // upper-case character range
    if (c >= 'A' && c <= 'Z') {
        // shifting the position of the input character
        // based on the shift parameter
        // and storing it as a new converted character
        // eg: entered 'A'(65) + shift(5) = 'F'(70)   
        c = c + SHIFT;
        
        // checks if after shifting the original input,
        // the newly shifted character is within the upper-case range
        if (c < 'A') {
            // V(86) = Z(90) - (A(65) - <(60) - 1);
            // if the char exceeds range,
            // backwards so start from Z,
            // shift backwards the number of characters on the ascii table
            // that I exceeded
            // eg: A(65) - <(60) is comparing based on the ascii table,
            // seeing what range of numbers exceeded the range
            c = 'Z' - ('A' - c - 1);
        } else if (c > 'Z') {
            // adding from A, downwards
            c = 'A' + (c - 'Z' - 1);
        }
        
    } else if (c >= 'a' && c <= 'z') {
        c = c + SHIFT;
        if (c < 'a') {
            c = 'z' - ('a' - c - 1);
        } else if (c > 'z') {
            c = 'a' + (c - 'z' - 1);
        }
    }
    return c;
}