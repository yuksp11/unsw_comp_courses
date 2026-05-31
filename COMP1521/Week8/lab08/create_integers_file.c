#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s filename start end\n", argv[0]);
        return 1;
    }
 
    const char *filename = argv[1];
    int start = atoi(argv[2]);
    int end   = atoi(argv[3]);
 
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: could not create file '%s'\n", filename);
        return 1;
    }
 
    for (int i = start; i <= end; i++) {
        fprintf(file, "%d\n", i);
    }
 
    fclose(file);
    return 0;
}
 