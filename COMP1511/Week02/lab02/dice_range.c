// Dice Range
// Reads the number of sides on a set of dice and how many of them are being rolled
// It then outputs the range of possible totals that these dice can produce as well as the average value
// by YUKTHA SRI PATHI (z5324137)
// 9 June 2021

#include <stdio.h>

int main(void) {
    int sides, dice_number;
    printf("Enter the number of sides on your dice: ");
    scanf("%d", &sides);
    printf("Enter the number of dice being rolled: ");
    scanf("%d", &dice_number);
    if (sides < 1 || dice_number < 1) {
        printf("These dice will not produce a range.\n");
    } else {
        // make max a double as well so that we can get it to 0 decimal places but
        // consider it a float so it can be calculated in the average equation
        double max;
        max = sides * dice_number;
        printf("Your dice range is %d to %.0lf.\n", dice_number, max);
        double average;
        average = (dice_number + max)/2;
        printf("The average value is %.6lf\n", average);
    }
    
    
    return 0;
}
    
    
    
