// Create a Simple Calculator, Reading Different Numbers of Integers
// scan in instructions until EOF and prints the output
// instruction is a sequence of positive integers
// The first integer identifies what type the instruction is.
// If the first number in the instruction is 1, 
// your program should print out the square of the next number in the instruction
// If the first number in the instruction is 2,
// your program should print out the value of the next number raised to the power of the number after next
// scanf similar to program painterbot.c
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>
#include <math.h>

int main(void) {
    int num1, num2, num3;
    printf("Enter instruction: ");
    int return_value = scanf("%d", &num1); 
    while (return_value == 1) {
        if (num1 == 1) {
            int square; // program should print out the square of the next number in the instruction
            scanf("%d", &num2);
            square = num2 * num2;
            printf("%d\n", square);
        } else if (num1 == 2 ) {
            int power; // program should print out the value of the next number raised to the power of the number after
            scanf("%d %d", &num2, &num3);
            power = pow(num2, num3);
            printf("%d\n", power);
        }
        printf("Enter instruction: ");
        return_value = scanf("%d", &num1);
    }
}
        
