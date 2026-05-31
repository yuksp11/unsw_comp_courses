#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {

    if (argc < 3) {
        fprintf(stderr, "Usage: %s <filename> <integers> ..\n", argv[0]);
        return 1;
    }   

    FILE *stream = fopen(argv[1], "w");
    if (stream == NULL) {
        fprintf(stderr, "%s: ", argv[0]);
        perror(argv[1]);
        return 1;
    }

    for (int i = 2; i < argc; i++) {
        
        // char *endptr;
        // long l = strtol(argv[arg], &endptr, 0);

        // if (argv[arg][0] == '\0' || *endptr != '\0' || l < 0 || l > 255) {
        //     fprintf(
        //         stderr, "%s: Invalid byte value '%s'\n", argv[0], argv[arg]
        //     );
        //     exit(1);
        // }

        // if (fputc((int)l, stream) == EOF) {
        //     fprintf(stderr, "%s: ", argv[0]);
        //     perror(argv[1]);
        //     return 1;
        // }
        int num = atoi(argv[i]);
        fputc(num, stream);
    }   

    fclose(stream);
    return 0;
}