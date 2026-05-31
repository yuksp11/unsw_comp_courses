// Encrypting Text with a Caesar Cipher
// Reads characters from its input
// writes the characters to its output encrypted with a Caesar cipher.
// A Caesar cipher shifts each letter a 
// certain number of positions in the alphabet.
// The number of positions to shift will be given 
// to your program as a command line argument.
// Characters other than letters should not be encrypted.
// Your program should stop only at the end of input.('\0')
// By Yuktha Sri Pathi (z5324137)

#include <stdio.h>
#include <stdlib.h>

int encrypt(int character, int shift);

int main(int argc, char *argv[]) {
    int character = getchar();
    int argument = 1;
    int shift;
    // converting the number given in the command-line
    // argument into a integer to be used
    shift = atoi(argv[argument]);
    //printf("atoi shift %d\n", shift);
    // checking for a positive shift
    if (shift >= 0) {
        // there are 26 alphabets 
        // when the shift is below 26, 
        // shift by the same input number.
        // when the shift exceeds 26, 
        // it will restart the number count from 1
        shift = shift % 26;
        //printf("positive mod shift %d\n", shift);
    } else if (shift < 0) {
        shift = -shift;
        shift = shift % 26;
        shift = -shift;
    }
    while (character != EOF) {
        character = encrypt(character, shift);
        // if doesnt pass through the function,
        // outputs inputed symbols as it is
        putchar(character);
        character = getchar();
    }
    return 0;
}

int encrypt(int character, int shift) {
    // upper-case character range
    if (character >= 'A' && character <= 'Z') {
        // shifting the position of the input character
        // based on the shift parameter
        // and storing it as a new converted character
        // eg: entered 'A'(65) + shift(5) = 'F'(70)   
        character = character + shift;
        
        // checks if after shifting the original input,
        // the newly shifted character is within the upper-case range
        if (character < 'A') {
            // V(86) = Z(90) - (A(65) - <(60) - 1);
            // if the char exceeds range,
            // backwards so start from Z,
            // shift backwards the number of characters on the ascii table
            // that I exceeded
            // eg: A(65) - <(60) is comparing based on the ascii table,
            // seeing what range of numbers exceeded the range
            character = 'Z' - ('A' - character - 1);
        } else if (character > 'Z') {
            // adding from A, downwards
            character = 'A' + (character - 'Z' - 1);
        }
        
    } else if (character >= 'a' && character <= 'z') {
        character = character + shift;
        if (character < 'a') {
            character = 'z' - ('a' - character - 1);
        } else if (character > 'z') {
            character = 'a' + (character - 'z' - 1);
        }
    }
    return character;
}
