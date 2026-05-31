// Solve Tom's Secret Code
// Allows you to scan in messages encrypted 
// with Tom's Secret Code, and then print
// them out (ending in a newline).
// Tom's Secret Code works two letters at a time. 
// Given some ciphertext (text that has been 
// encrypted with Tom's Secret Code), take the first two letters.
// The first letter of the plaintext (unencrypted text)
// is the letter with the smaller ascii value of
// those two encrypted letters.
// For example, if the first two letters of ciphertext were "GD",
// the first letter of the plaintext would be "D".
// By Yuktha Sri Pathi (z5324137)

#include <stdio.h>

int main(void) {
    // use getchar to read characters
    int character = getchar();
    int character2 = getchar();
    // ignore the last char for an odd number
    while (character != EOF && character2 != EOF) {
        if (character < character2) {
            putchar(character);    
        } else {
            putchar(character2);
        } 
        character = getchar();
        character2 = getchar();
    }
   
    printf("\n");
    return 0;
}