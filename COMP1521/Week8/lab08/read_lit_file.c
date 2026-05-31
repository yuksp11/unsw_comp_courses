#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        fprintf(stderr, "Could not open file '%s'\n", argv[1]);
        return 1;
    }

    // check magic number "LIT"
    int magic[3];
    magic[0] = fgetc(file);
    magic[1] = fgetc(file);
    magic[2] = fgetc(file);
    if (magic[0] != 'L' || magic[1] != 'I' || magic[2] != 'T') {
        fprintf(stderr, "Failed to read magic\n");
        return 1;
    }

    int num_bytes_char;
    while ((num_bytes_char = fgetc(file)) != EOF) {

        // first byte of record: must be '1' to '8'
        if (num_bytes_char < '1' || num_bytes_char > '8') {
            fprintf(stderr, "Invalid record length\n");
            return 1;
        }

        // convert to integer
        int num_bytes = num_bytes_char - '0';

        // read the integer byte by byte (little-endian)
        unsigned long long value = 0;
        for (int i = 0; i < num_bytes; i++) {
            int byte = fgetc(file);
            if (byte == EOF) {
                fprintf(stderr, "Failed to read record\n");
                return 1;
            }
            // shift byte into the correct position
            value = value | ((unsigned long long)byte << (i * 8));
        }

        printf("%llu\n", value);
    }

    fclose(file);
    return 0;
}