#include <stdio.h>
#include <stdlib.h>

#define SERIES_MAX 30

int fib(int num) {
    if (num <= 1) {
        return num;
    } else {
        return fib(num - 1) + fib(num - 2);
    }
}

int main(void) {
    int num;
    while (scanf("%d", &num) != EOF) {
        if (num > 30) {
            return 0;
        } else {
            int output = fib(num);
            printf("%d\n", output);
        }
    }
    return EXIT_SUCCESS;
}
