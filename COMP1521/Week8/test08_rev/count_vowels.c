#include <stdlib.h>
#include <stdio.h>
#include <string.h>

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
    int vowels = 0;
    while ((c = fgetc(stream)) != EOF) {
        if (strchr("aeiouAEIOU", c) != NULL) {
            vowels++;
        }
    }
    printf("%d\n", vowels);
    fclose(stream);
    return 0;
}