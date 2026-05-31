#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <errno.h>


int main(int argc, char *argv[]) {
    assert(argc == 5);

    char *path1 = argv[1];
    off_t off1 = atoi(argv[2]);
    char *path2 = argv[3];
    off_t off2 = atoi(argv[4]);

    FILE *file1 = fopen(path1, "r");
    if (!file1) {
        fprintf(stderr, "%s - %s:%s():%d - fopen(\"%s\") - %s\n", argv[0], __FILE__, __func__, __LINE__ - 2, path1, strerror(errno));
        exit(1);
    }

    FILE *file2 = fopen(path2, "r");
    if (!file2) {
        fprintf(stderr, "%s - %s:%s():%d - fopen(\"%s\") - %s\n", argv[0], __FILE__, __func__, __LINE__ - 2, path2, strerror(errno));
        exit(1);
    }

    fseek(file1, off1, SEEK_SET);
    fseek(file2, off2, SEEK_SET);

    int byte1 = fgetc(file1);
    int byte2 = fgetc(file2);
    
    if (byte1 == EOF || byte2 == EOF || byte1 != byte2) {
        printf("byte %lu in %s and byte %lu in %s are not the same\n",
            off1, path1, off2, path2
        );
    } else {
        printf("byte %lu in %s and byte %lu in %s are the same\n",
            off1, path1, off2, path2
        );
    }
    
    fclose(file1);
    fclose(file2);
}