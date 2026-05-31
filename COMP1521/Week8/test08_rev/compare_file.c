#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <filename1> <filename2>\n", argv[0]);
        return 1;
    }

    FILE *file1 = fopen(argv[1], "r");
    if (file1 == NULL) {
        fprintf(stderr, "%s: ", argv[0]);
        perror(argv[1]);
        return 1;
    }

    FILE *file2 = fopen(argv[2], "r");
    if (file2 == NULL) {
        fprintf(stderr, "%s: ", argv[0]);
        perror(argv[2]);
        return 1;
    }

    ssize_t byte_position = 0;
    int byte1, byte2;
    // calculating the length of each of the files in bytes
    while (1) {
        byte1 = fgetc(file1);
        byte2 = fgetc(file2);
        if (byte1 != byte2 || byte1 == EOF) {
            break;
        }
        byte_position++;
    }

    if (byte1 == byte2) {
        printf("Files are identical\n");
    } else if (byte1 == EOF) {
        printf("EOF on %s\n", argv[1]);
    } else if (byte2 == EOF) {
        printf("EOF on %s\n", argv[2]);
    } else {
        printf("Files differ at byte %zd\n", byte_position);
    }

    fclose(file1);
    fclose(file2);
    return 0;
}
