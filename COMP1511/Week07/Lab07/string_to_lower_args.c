// Print out command line arguments in lower case
// reads command line arguments then prints them out
// When it prints out, it will convert 
// all upper case letters to lower case
// no conversion required for non-upper case letters
// This program was written By Yuktha Sri Pathi (z5324137)
// on 13 July 2021
 
#include <stdio.h>
#include <ctype.h>

// int argc counts the number of arguments entered
// char *argv[] stores each character inputted
int main(int argc, char *argv[]) {
    int i = 1;
    // to loop through each argument(word)
    while (i < argc) {
        int j = 0;
        // i stands for the argument index, start from zero 
        // j stands for the character(letter) index of THAT argument(word)
        // this while loop loops through each character.
        // while loop stops when the end of the command is reached
        // '\0' is present after the last character of the whole argument is entered
        // treat it somewhat like a 2D array
        while (argv[i][j] != '\0') {
            // checks if each character is an upper case letter
            if (argv[i][j] >= 'A' && argv[i][j] <= 'Z') {
                // if the character is an upper case letter,
                // uses the function tolower() from the <ctype.h> library
                // to convert the upper case letter directly to a lower case letter.
                // stores the newly converted character(a lower case letter) 
                // in the variable int new_character.
                int new_character = tolower(argv[i][j]);
                // use putchar to output the newly converted character
                putchar(new_character);
            } else {
                // enters this else if it is a non-upper case letter
                // use putchar to output the character
                putchar(argv[i][j]);
            }
            j++;
        }
        // adding a space before going on to the next word
        printf("  ");
        i++;
    }
    printf("\n");
    return 0;
}



