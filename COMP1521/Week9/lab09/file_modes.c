#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>


int main(int argc, char *argv[]) {

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <path1> [path2 ...]\n", argv[0]);
        return 1;
    }

    // The 9 permission bits from most significant to least significant
    // Each group of 3 bits: read, write, execute for owner, group, other
    char symbols[] = "rwxrwxrwx";

    // iterate through every pathname
    for (int i = 1; i < argc; i++) {
        // filling struct stat with data
        struct stat s;
        if (stat(argv[i], &s) != 0) {
            perror(argv[i]);
            continue;
        }
        // S_ISDIR checks if it's a directory
        // if true, prints 'd' first, else prints '-'
        char type = S_ISDIR(s.st_mode) ? 'd' : '-';
        printf("%c", type);

        // looping through all 9 permission bits
        for (int bit = 8; bit >= 0; bit--) {
            // mask to isolate that specific but
            if (s.st_mode & (1 << bit)) {
                printf("%c", symbols[8 - bit]);
            } else {
                printf("-");
            }
        }
        printf(" %s\n", argv[i]);
    }
    return 0;
}
