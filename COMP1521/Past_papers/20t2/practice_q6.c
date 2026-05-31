#include <stdlib.h>
#include <stdio.h>

int main(int argc, char *argv[]) {

    FILE *stream = fopen(argv[1], "r");

    int c;
    int byte_count = 0;
    while ((c = fgetc(stream)) != EOF) {
        if (c >= 0 && c <= 127) {
            byte_count++;
        }
    }

    printf("%s contains %d ASCII bytes\n", argv[1], byte_count);
    fclose(stream);
    return 0;
}
