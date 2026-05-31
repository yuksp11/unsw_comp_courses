#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <filename> <position1> [<position2> <position3> ...]\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");

    if (fp == NULL) {
        perror(argv[1]);
        return 1;
    }

    for (int i = 2; i < argc; i++) {
        long long pos = atoll(argv[i]);
        // move to a position x bytes from start of file
        // then read 1 byte
        // fseek returns 0 on success
        if (fseek(fp, pos, SEEK_SET) != 0) {
            fprintf(stderr, "fseek failed for position %lld\n", pos);
            continue;
        }

        int byte = fgetc(fp);
        if (byte == EOF) {
            fprintf(stderr, "Position %lld is beyond end of file\n", pos);
            continue;
        }
        // checks if byte isd printable
        if (isprint(byte)) {
            printf("%d - 0x%02X - '%c'\n", byte, byte, byte);
        } else {
            printf("%d - 0x%02X\n", byte, byte);
        }
    }

    fclose(fp);
    return 0;
}