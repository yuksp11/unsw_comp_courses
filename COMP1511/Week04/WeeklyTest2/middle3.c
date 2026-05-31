// Print The Middle Integer of 3 Integers 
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
    printf("Middle: ");

    if ( num_1 <= num_2 && num_1 <= num_3 ) { // when num_1 is the smallest
        if ( num_2 <= num_3) {
            printf("%d\n", num_2);
        } else {
            printf("%d\n", num_3); 
        }
        
    } else if ( num_2 <= num_1 && num_2 <= num_3 ) { // when num_2 is the smallest
        if ( num_1 <= num_3) {
            printf("%d\n", num_1);
        } else {
            printf("%d\n", num_3);
        }
    } else if ( num_3 <= num_1 && num_3 <= num_2 ) { // when num_3 is the smallest
        if ( num_1 <= num_2) {
            printf("%d\n", num_1);
        } else {
            printf("%d\n", num_2);
        }
    
    }
    return 0;


}