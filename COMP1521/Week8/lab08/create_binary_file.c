#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename byte1 byte2 ...\n", argv[0]);
        return 1;
    }
 
    const char *filename = argv[1];
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: could not create file '%s'\n", filename);
        return 1;
    }
 
    for (int i = 2; i < argc; i++) {  
        int byte = atoi(argv[i]);
        fputc(byte, file);
    }
 
    fclose(file);
    return 0;
}
 