// Print The Direction of Three Numbers
// Read 3 numbers and indicate whether they are;
// Strictly increasing (called "up"), strictly decreasing (called "down"), or neither ("neither")
// "Strictly Increasing" means that each number is larger than the previous 
// the sequence "3 4" is strictly increasing, but "3 3" is not
// "Strictly Decreasing" means that each number is less than the previous
// the sequence "3 2" is strictly decreasing, but "3 3" is not
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    double num_1, num_2, num_3;
    printf("Please enter three numbers: ");
    scanf("%lf %lf %lf", &num_1, &num_2, &num_3);
    
    if (num_1 < num_2) {
        if (num_2 < num_3) {
            printf("up\n");
        } else {
            printf("neither\n");
        }
    } else if (num_1 > num_2) {
        if (num_2 > num_3) {
            printf("down\n");
        } else {
            printf("neither\n");
        }
    } else if (num_1 == num_2) {
        printf("neither\n");
    }
    return 0;
}