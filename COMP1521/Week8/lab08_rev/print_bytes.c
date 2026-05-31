#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *stream = fopen(argv[1], "r");
    if (stream == NULL) {
        fprintf(stderr, "%s: ", argv[0]);
        perror(argv[1]);
        return 1;
    }
    int c;
    size_t n_bytes_read = 0;
    while ((c = fgetc(stream)) != EOF) {
        printf("byte %4ld: %3d 0x%02x", n_bytes_read, c, c);
        if (isprint(c)) {
            printf(" '%c'\n", c);
        } else {
            printf("\n");
        }
        n_bytes_read++;
    }

    fclose(stream);
    return 0;
}