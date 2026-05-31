#include <stdio.h>

#define SIZE 50

void f(int b[SIZE]);

int main(void) {
    int a[5] = {0};

    f(a);
    printf("%d\n", a[2]);
    return 0;

}

void f(int b[SIZE]) {
    b[2] = 3;
}