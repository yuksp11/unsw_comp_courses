// Loop Sum
// reads an integer n from standard input
// then scans in n integers from standard input
// adds them together, then prints the sum
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int loop_num;
    int i = 0;
    int integer;
    int sum = 0;
    printf("How many numbers: ");
    scanf("%d", &loop_num);
    while (i < loop_num) {
        scanf("%d", &integer);
        sum = sum + integer;
        i++;
    }

    printf("The sum is: %d\n", sum);

    return 0;
}


