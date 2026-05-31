#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    // seek to end to get file size
    fseek(file, 0, SEEK_END);
    // ftell returns current position, gives total file size in bytes
    long long size = ftell(file);

    if (size == 0) {
        fclose(file);
        return 0;
    }

    // start scanning backwards from the end
    long long pos = size - 1;

    // if last byte is '\n', skip it
    fseek(file, pos, SEEK_SET);
    if (fgetc(file) == '\n') {
        pos--;
    }

    // walk backwards looking for a '\n'
    while (pos >= 0) {
        fseek(file, pos, SEEK_SET);
        int c = fgetc(file);
        if (c == '\n') {
            // found the '\n' before the last line
            pos++;  // move past the '\n'
            break;
        }
        pos--;
    }

    // if pos < 0, no '\n' was found, print entire file
    if (pos < 0) {
        pos = 0;
    }

    // seek to start of last line and print
    fseek(file, pos, SEEK_SET);
    int c;
    while ((c = fgetc(file)) != EOF) {
        putchar(c);
    }
    
    fclose(file);
    return 0;
}