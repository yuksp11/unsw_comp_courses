#include <stdio.h>

void sum_nums(int a, int b, int *sum);
int *max(int *a, int *b);

int main(void) {

    int x = 3;
    int y = 2;
    int *bigger_location = max(&x, &y);
    printf("location of x is &p\n", &x);
    printf("location of y is &p\n", &y);
    printf("location of bigger number is &p\n", bigger_location);

    int sum;
    sum_nums(x,y, &sum);
    printf("sum is %d\n", sum);

}
// Write an int* function which returns the address of the greater of
// two integers passed by reference
int *max(int *a, int *b) {

    // a is of type int *
    // b is of type int *
    // *a is of type int
    // *b is of type int

    if (*a > *b) {
        return a;
    }  else {
        return b;
    }
}

void sum_nums(int a, int b, int *sum) {

    *sum = a + b;
}