// Ordering Three Integers Without If Statements
// Reads 3 integers and prints them from smallest to largest
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {

    int num_1, num_2, num_3;
    printf("Enter integer: ");
    scanf("%d", &num_1);
    printf("Enter integer: ");
    scanf("%d", &num_2);
    printf("Enter integer: ");
    scanf("%d", &num_3);


    int max1 = (num_1 >= num_2 && num_1 >= num_3) * num_1;  //num_1 greater, when these equations satisfy, 1 * num_1
    int max2 = (num_2 > num_1 && num_2 >= num_3) * num_2;  // when the equations don't satisfy, returns 0 
    int max3 = (num_3 > num_1 && num_3 > num_2) * num_3; // > sign
    int max = max1 + max2 + max3;
    int min1 = (num_1 <= num_2 && num_1 <= num_3) * num_1; // < sign
    int min2 = (num_2 < num_1 && num_2 <= num_3) * num_2; 
    int min3 = (num_3 < num_1 && num_3 < num_2) * num_3;
    int min = min1 + min2 + min3;
    int middle_num = num_1 + num_2 + num_3 - max - min; // to find out the last standing number AKA middle
    
    printf("The integers in order are: %d %d %d\n", min, middle_num, max);

    return 0;
      
    }
     

    