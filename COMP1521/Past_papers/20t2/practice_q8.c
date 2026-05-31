#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

int utf_8_width(int byte) {
    if ((byte & 0b10000000) == 0b00000000) return 1;
    if ((byte & 0b11100000) == 0b11000000) return 2;
    if ((byte & 0b11110000) == 0b11100000) return 3;
    if ((byte & 0b11111000) == 0b11110000) return 4;

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *stream = fopen(argv[1], "r");
    if (stream == NULL) {
        fprintf(stderr, "%s: ", argv[0]);
        perror(argv[1]);
        exit(1);
    }

    int count = 0;
    int c;
    while ((c = fgetc(stream)) != EOF) {
        int width = utf_8_width(c);

        if (width == 0) {
            printf("%s: invalid UTF-8 after %d valid UTF-8 characters\n", argv[1], count);
            exit(0);
        }
        // validate continuation bytes
        // enters the loop when the width is 2,3, or 4
        for (int j = 1; j < width; j++) {
            int next = fgetc(stream);
            if (next == EOF || (next & 0b11000000) != 0b10000000) {
                printf("%s: invalid UTF-8 after %d valid UTF-8 characters\n", argv[1], count);
                exit(0);
            }
        }
        count++;
    }

    printf("%s: %d UTF-8 characters\n", argv[1], count);
    fclose(stream);
    return 0;
}


    // int count = 0;
    // int c;
    // while ((c = fgetc(stream)) != EOF) {
    //     int width = utf_8_width(c);

    //     if (width != 0) {
    //         count ++;
    //         fseek(stream, width - 1, SEEK_CUR);
    //     } else {
    //         fprintf(stderr, "%s: invalid UTF-8 after %d valid UTF-8 characters", argv[1], count);
    //     }
    // }

    // printf("%s: %d UTF-8 characters\n", argv[1], count);
    // fclose(stream);
    // return 0;