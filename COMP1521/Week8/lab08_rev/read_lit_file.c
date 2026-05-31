#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define LIT_MAGIC "LIT"
#define LIT_MAGIC_LEN 3

#define eprintf(...) fprintf(stderr, __VA_ARGS__)

uint64_t le_bytes_to_uint64(uint8_t *bytes, int num_bytes) {
    uint64_t result = 0;
    for (int i = 0; i < num_bytes; i++) {
        result |= (uint64_t)bytes[i] << (i * 8);
    }
    return result;
}


int main(int argc, char *argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *stream = fopen(argv[1], "r");
    if (stream == NULL) {
        fprintf(stderr, " %s: ", argv[0]);
        perror(argv[1]);
        exit(1);
    }

    char magic[LIT_MAGIC_LEN];
    if (fread(magic, 1, LIT_MAGIC_LEN, stream) != LIT_MAGIC_LEN) {
        eprintf("Failed to read magic\n");
        return 1;
    }

    if (strncmp(magic, LIT_MAGIC, LIT_MAGIC_LEN) != 0) {
        eprintf("Invalid magic\n");
        return 1;
    }

    int record_num_bytes;

    while ((record_num_bytes = fgetc(stream)) != EOF) {
        if (record_num_bytes < '1' || record_num_bytes > '8') {
            eprintf("Invalid record length\n");
            return 1;
        }

        int num_bytes = record_num_bytes - '0';

        uint8_t *bytes = malloc(num_bytes);
        if (bytes == NULL) {
            perror("malloc");
            return 1;
        }

        if (fread(bytes, 1, num_bytes, stream) != num_bytes) {
            eprintf("Failed to read record\n");
            return 1;
        }

        uint64_t value = le_bytes_to_uint64(bytes, num_bytes);
        printf("%lu\n", value);

        free(bytes);
    }


    fclose(stream);
    return 0;
}