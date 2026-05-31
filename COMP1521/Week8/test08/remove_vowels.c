#include <stdio.h>

int main(int argc, char *argv[]) {
    FILE *file1 = fopen(argv[1], "r"); // source file
    FILE *file2 = fopen(argv[2], "w"); // destination file

    int c;
    while ((c = fgetc(file1)) != EOF) {
        if (!(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
            c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U')) {
            // if there is not a vowel, output it to the destination file
            fputc(c, file2);
        }
    }

    fclose(file1);
    fclose(file2);
    return 0;
}