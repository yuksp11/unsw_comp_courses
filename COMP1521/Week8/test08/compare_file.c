#include <stdio.h>

int main(int argc, char *argv[]) {
    FILE *file1 = fopen(argv[1], "rb");
    FILE *file2 = fopen(argv[2], "rb");

    int c1, c2;
    long long byte = 0;

    while (1) {
        c1 = fgetc(file1);
        c2 = fgetc(file2);

        if (c1 == EOF && c2 == EOF) {
            printf("Files are identical\n");
            break;
        }

        if (c1 != EOF && c2 == EOF) {
            printf("EOF on %s\n", argv[2]);
            break;
        }

        if (c1 == EOF && c2 != EOF) {
            printf("EOF on %s\n", argv[1]);
            break;
        }

        if (c1 != c2) {
            printf("Files differ at byte %lld\n", byte);
            break;
        }

        byte++;
    }

    fclose(file1);
    fclose(file2);
    return 0;

}