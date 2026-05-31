#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {

    if (argc < 3) {
        fprintf(stderr, "Usage: %s <file> <positions..>\n", argv[0]);
        return 1;
    }

    FILE *stream = fopen(argv[1], "r");
    if (stream == NULL) {
        fprintf(stderr, "%s: ", argv[0]);
        perror(argv[1]);
        return 1;
    }

    int c;
    for (int i = 2; i < argc; i++) {
        size_t offset = atoi(argv[i]);
        fseek(stream, offset, SEEK_SET);
        if ((c = fgetc(stream)) != EOF) {
            printf("%2d - 0x%02X", c, c);
            if (isprint(c)) {
                printf(" - '%c'", c);
            }
            printf("\n");
        }
    }

    fclose(stream);
    return 0;
}