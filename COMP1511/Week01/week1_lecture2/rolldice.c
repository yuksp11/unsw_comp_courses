//user rolls 2 dices and enters the values of 2 dices
//program tells them if dice sum to secret number

#include <stdio.h>
#define secret_number 9

int main(void) {
    int dice1;
    int dice2;
    
   printf("Enter dice 1: ");
   scanf("%d", &dice1);
   printf("Enter dice 2: ");
   scanf("%d", &dice2);
   
   int dice_sum = dice1 + dice2;
   //printf("Dice sum is %d\n", dice_sum);
   
   if (dice_sum == secret_number) {
        printf("You rolled the secret number.\n");
   }
   if (dice_sum > secret_number) {
        printf("Bigger than the secret number.\n");
   }
   if (dice_sum < secret_number) {
        printf("Smaller than the secret number.\n"); 
   }
   
   return 0;
   
}
   
