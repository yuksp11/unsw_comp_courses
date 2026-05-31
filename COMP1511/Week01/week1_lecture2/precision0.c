#include <stdio.h>

int main(void) {
    // 0.1 can not be precisely represented as a double
    double a = 0.1;
    double b = 1 - (a + a + a + a + a + a + a + a + a + a);
    
    // prints 1.11022e-16
    printf("%g\n", b);
    
    return 0;
}
