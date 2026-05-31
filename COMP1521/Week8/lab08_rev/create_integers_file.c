#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

        if (argc != 4) {
                fprintf(stderr,  "Usage: %s <filename> < beginning of a range of integers> <end of a range of integers> \n", argv[0]);
                return 1; 
        }

        FILE *stream = fopen(argv[1], "w");
        if (stream == NULL) {
                fprintf(stderr, "%s: ", argv[0]);
                perror(argv[1]);
                return 1;
        }

        int start =  atoi(argv[2]);
        int end = atoi(argv[3]);

        for (int i = start; i <= end; i++) {
                fprintf(stream, "%d\n", i);
        }

        fclose(stream);
        return 0;
}