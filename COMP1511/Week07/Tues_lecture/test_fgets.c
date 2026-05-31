#include <stdio.h>

int main(void) {
    char line[256];
    printf("Enter a line: ");
    fgets(line, 256, stdin);

    int i = 0;
    while (line[i] != 0) {
        printf("line[%d] = %d\n", i, line[i]);
        i++;
    }
    return 0;
}