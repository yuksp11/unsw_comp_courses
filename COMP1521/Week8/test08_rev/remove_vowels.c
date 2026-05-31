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

    FILE *file2 = fopen(argv[2], "w");
    if (file2 == NULL) {
        fprintf(stderr, "%s: ", argv[0]);
        perror(argv[2]);
        return 1;
    }

    int c;
    while((c = fgetc(file1))!= EOF) {
        if (strchr("aeiouAEIOU", c) == NULL) {
            fputc(c, file2);
        }    
    }
    fclose(file1);
    fclose(file2);
    return 0;
}