// Encrypting Text with a Substitution Cipher
// Reads characters from its input 
// and writes the characters to its output encrypted with
// a Substitution cipher.
// A Substitution cipher maps each letter to another letter.
// The mapping will be given to your program 
// as a single command line argument.
// This command line argument will contain 26 characters:
// an ordering of the letters 'a'..'z'.
// Characters other than letters should not be encrypted.
// Your program should stop only at the end of input.
// Your program should contain at least one function other than main.
// By Yuktha Sri Pathi (z5324137)

#include <stdio.h>
#include <stdlib.h>

int encrypt(int character, char *argv[]);

int main(int argc, char *argv[]) {
    int character = getchar();
    // i stands for the argument index, start from zero 
    // j stands for the character(letter) index of THAT argument(word)
    // this while loop loops through each character.
    // while loop stops when the end of the command is reached
    // '\0' is present after the last character of the whole argument is entered
    // treat it somewhat like a 2D array
    while (character != EOF) {
        // stores the converted character by calling the func
        character = encrypt(character, argv);
        // outputs the converted character based on 
        // my new alphabet system
        putchar(character);
        character = getchar();
    }    
    return 0;
}

int encrypt(int character, char *argv[]) {
    int index = 0;
    int character2 = character;
    // if the inputted character is within the
    // upper-case letters range,
    if (character >= 'A' && character <= 'Z') {
        // to find the difference between the inputted
        // character and first letter of the range(A).
        // the variable count now stores the 
        // index of the inputted character in the alphabet system.
        index = character - 'A';
        // the same steps apply for finding the index in the 
        // lower-case letters range
    } else if (character >= 'a' && character <= 'z') {
        index = character - 'a'; 
    }
    // if the inputted character is within the
    // upper-case letters range,
    // character2 is a new variable to prevent overwrite.
    if (character2 >= 'A' && character2 <= 'Z') {
        // argv[1][count] is the alphabet in the new alphabet
        // series that matches the index of the original
        // alphabet series as the inputted character was.
        // this variable 'character' stores the ascii code 
        // of the new corresponding alphabet that has 
        // to be outputted in place of the inputted character.
        // However, right now it stores the ascii code
        // of the lower-case of that character i want to output.
        character = argv[1][index]; 
        // Converting the ascii code of the lower-case letter,
        // into that of the upper-caser letter.
        // (character -'a'): finds the gap between the
        // lower-case of the want-to-output character
        // and the 'a' which is the first letter of the lower-case range.
        // (character - 'a' + 'A'): now adds that gap to 'A',
        // which is the first letter of the upper-case range.
        // this results in finding the ascii code of the corresponding
        // upper-case character to be outputted.
        //character = character - 'a' + 'A';
        character = character - 32;
    } else if (character2 >= 'a' && character2 <= 'z') {
        // since argv[1][count] is already storing the lower-case
        // of the letter i want to output,
        // 'character' here stores the ascii of the lower-case letter
        character = argv[1][index]; 
    }    
    return character; 
}