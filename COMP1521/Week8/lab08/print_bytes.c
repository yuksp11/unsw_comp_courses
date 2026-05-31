#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


void print_bytes(const char* filename) {
        
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: could not create file '%s'\n", filename);
        return;
    }
 
    int c;
    long byte = 0;
    while ((c = fgetc(file)) != EOF) {
        if (isprint(c)) {
            printf("byte %4ld: %3d 0x%02x '%c'\n", byte, c, c, c);
        } else {
            printf("byte %4ld: %3d 0x%02x\n", byte, c, c);
        }
        byte++;
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }
 
    const char *filename = argv[1];
    print_bytes(filename);

    return 0;
}
 