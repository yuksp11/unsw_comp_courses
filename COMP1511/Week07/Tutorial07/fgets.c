#include <stdio.h>

int main(void) {
    char my_string[8];

    fgets(my_string, 8, stdin);
    
    printf("my_string is %s\n", my_string);
}