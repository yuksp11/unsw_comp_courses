#include <stdio.h>

int main(void) {
    // C has a shorthand  for char arrays containing a sequence of
    // ASCII codes with an extra 0 value marking the end 
    // Its "Andrew Rocks!";
    
    char ascii_codes[] = "Andrew Rocks!\n";
    
    int i = 0;
    while (ascii_codes[i] != 0) {
        putchar(ascii_codes[i]);
        i = i + 1;
    }

    return 0;
}