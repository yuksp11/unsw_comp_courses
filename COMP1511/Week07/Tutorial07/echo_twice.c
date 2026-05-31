#include <stdio.h>

#define MAX 4096

int main(void) {
    char my_string[MAX];

    while (fgets(my_string, MAX, stdin) != NULL) {
        printf("%s", my_string);
        printf("%s", my_string);
    }
}