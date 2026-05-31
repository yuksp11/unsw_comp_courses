#include <stdio.h>

int main(void) {
    char ascii_codes[] = "Andrew Rocks!\n"; //defining what's inside the char array

    // Many C library functions work with zero-terminated char arrays

    // puts prints a zero-terminated char array
    fputs(ascii_codes, stdout);

    // printf "%s" also prints a zero-terminated char array
    printf("%s", ascii_codes);
    return 0;
}

// %c; expect an ASCII code in an int variable