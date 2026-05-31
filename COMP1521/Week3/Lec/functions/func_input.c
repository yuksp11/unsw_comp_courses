#include <stdio.h>

void f(int x);

int main(void) {
    printf("calling function f\n");
    f(22);
    printf("back from function f\n");
    return 0;
}

void f(int x) {
    printf("in function f\n");
    printf("%d", x);
    putchar('\n');
}
