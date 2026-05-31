#include <stdio.h>

int main(int argc, char *argv[]) {
    FILE *file = fopen(argv[1], "r");

    int vowels_count = 0;
    int c;

    while ((c = fgetc(file)) != EOF) {
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
            c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U') {
            vowels_count++;
        }
    }

    printf("%d\n", vowels_count);

    fclose(file);
    return 0;
}