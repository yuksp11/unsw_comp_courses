#include <stdio.h>

// returns the acsii of the chracter entered in 

int main(void) {
    printf("Enter a character: ");
    int c = getchar();
    printf("I read %d which is %c\n", c, c);
    return 0;
}