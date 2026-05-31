#include <stdio.h>

int main(void) {
    // 9007199254740993 can not be precisely represented as a double
    double d = 9007199254740993;

    // prints 9007199254740992.000000
    printf("%lf\n", d);

    return 0;
}
