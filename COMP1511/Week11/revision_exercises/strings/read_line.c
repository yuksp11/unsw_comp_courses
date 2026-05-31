// Read a line of input.
// Created by
// Yuktha Sri Pathi (z5324137)

#include <stdio.h>

#define BUFFER_LENGTH 16

void read_line(int buffer_len, char *buffer);

int main(int argc, char *argv[]) {
    // Declare a buffer.  In this case, we're declaring and using a
    // 64-byte buffer, but this could be any length you like, and in
    // our tests you will be required to handle arrays of any length.
    char buffer[BUFFER_LENGTH] = {0};

    // Read in a line...
    read_line(BUFFER_LENGTH, buffer);

    // ... and print it out.  The `%s` format code prints a string.
    printf("<%s>\n", buffer);

    return 0;
}

// Reads a line of input into `buffer`, excluding the newline;
// then ensures that `buffer` is a null-terminated string.
void read_line(int buffer_len, char *buffer) {

    int i = 0;
    int ch = getchar();

    // we do i < (buffer_len - 1) because you want to loop to the second 
    // last blank of the array and stop, with the last blank  
    // reserved for the '\0' character at the end.
    while (ch != EOF && ch != '\n' && i < (buffer_len - 1)) {

        buffer[i] = ch;

        i++;
        ch = getchar();
           
    }
    // for the last blank
    buffer[i] = '\0';

}