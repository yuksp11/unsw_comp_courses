#include <stdio.h>

int main(int argc, char *argv[]) {
    printf("hello\n");
    printf("%d\n", argc);

    int i = 0;
    while (i < argc) {
        printf("%s\n", argv[i]);
        i++;
    }
    int num = atoi(argv[2]);
    printf("num is %d\n")

    return 0;
}

