#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    assert(argc == 4);
    int n = atoi(argv[1]);
    char *f_old = argv[2];
    char *f_new = argv[3];
    // use stat to find the size of the file
    struct stat s;
    assert(stat(f_old, &s) == 0);

    int desired_size = s.st_size - n;
    FILE *file_old = fopen(f_old, "r");
    FILE *file_new = fopen(f_new, "w");
    assert(file_old && file_new);

    int c;
    for (int i = 0; i < desired_size; i++) {
        c = fgetc(file_old);
        if (c == EOF) {
            break;
        }
        fputc(c, file_new);
    }
    
    fclose(file_new);
    fclose(file_old);
    return 0;
}