#include <stdio.h>

int main(int argc, char *argv[]) {

    printf("argc = %d\n", argc);

    printf("My name is %s\n", argv[0]);

    // print command line arguments
    int i = 1;
    while (i < argc) {
        printf("Argument %d is: %s\n", i, argv[i]);
        i = i + 1;
    }

    return 0;
}