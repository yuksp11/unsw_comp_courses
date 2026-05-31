#include <stdio.h>

void powers(double x, double *square, double *cube, double *fourth_power);
int main(void) {
    double s, c, f;

    powers(42, &s, &c, &f);

    printf("42^2 = %lf\n", s);
    printf("42^3 = %lf\n", c);
    printf("42^4 = %lf\n", f);
    return 0;
}

// given a number calculate sis 2nd third and 4th powers
void powers(double x, double *square, double *cube, double *fourth_power) {
    *square = x * x;
    *cube = x * x * x;
    *fourth_power = x * x * x * x;
}