#include <stdio.h>

int get_larger(int first_num, int second_num);

int main(void) {
    int num1, num2;
    printf("PLease enter 2 integers: ");
    scanf("%d %d", &num1, &num2);

    int larger_num = get_larger(num1, num2);
    printf("The larger number is %d\n", larger_num);
}
// return type, function name, function input
int get_larger(int first_num, int second_num) {
    int larger = first_num;
    if (second_num > first_num) {
        larger = second_num;
    }

    return larger;
}
