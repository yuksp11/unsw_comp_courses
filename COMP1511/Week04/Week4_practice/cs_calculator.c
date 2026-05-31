#include <stdio.h>
#include <math.h>

int main(void) {
    int num1, num2, num3;
    printf("Enter instruction: ");
    int return_value = scanf("%d", &num1);
    while (return_value == 1) {
        if (num1 == 1) {
            scanf("%d", &num2);
            int sqaure = num2 * num2;
            printf("%d\n", sqaure);
        } else if (num1 == 2) {
            scanf("%d %d", &num2, &num3);
            int power = pow(num2, num3);
            printf("%d\n", power); 
        }
        printf("Enter instruction: ");
        return_value = scanf("%d", &num1);
    }
    
    return 0;
}