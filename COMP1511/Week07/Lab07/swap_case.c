// Its a Case of Swapping
// Program that writes the same characters to its output with
// lower case letters converted to upper case
// and upper case letters converted to lower case
// swap_case.c
// This program was written By Yuktha Sri Pathi (z5324137)
// on 13 July 2021
 
#include <stdio.h>

int swap_case(int character);


int main(void) {
    // use getchar to read characters
    int character = getchar();

    while (character != EOF) {
        // the new_character variable stores the converted character
        int new_character = swap_case(character);

        // use putchar to output each character
        putchar(new_character);

        //loop will exit when ^D (EOF) typed
        character = getchar(); 
    }

    return 0;
}

// Function to print out a string that has had it's cases swapped

int swap_case(int character) {
    // checks if the character is a lower case 
    // and converts it to an upper case
    if (character >= 'a' && character <= 'z') {
        // to find out which letter of the alphabet we need to swap to an upper case
        // finding the difference in range between the input character
        // and the first letter 'a'
        int alphabetPosition = character - 'a'; 
        return 'A' + alphabetPosition;

    // checks if the character is an upper case 
    // and converts it to a lower case
    } else if (character >= 'A' && character <= 'Z') {
        // to find out which letter of the alphabet we need to swap to a lower case
        int alphabetPosition = character - 'A'; 
        return 'a' + alphabetPosition;
    
    } else {
        // returns the character unchanged
        return character;
    }
}
