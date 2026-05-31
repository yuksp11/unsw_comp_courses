#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {

    assert(argc == 2);

    FILE *stream = fopen(argv[1], "r");

    int byte;
    int count = 0;
    while ((byte = fgetc(stream)) != EOF) {
        for (int i = 0; i < 8; i++) {
            if (byte & (1u << i)) {
                count++;
            }
        }
    }
    printf("%s has %d bits set\n", argv[1], count);
    fclose(stream);
    return 0;
}