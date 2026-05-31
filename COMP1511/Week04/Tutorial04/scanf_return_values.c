// the return_value can be 1 (successful integer scanned)
// the return_value can be 0 (an integer NOT succesfully scanned)
// when i type "control D", it ends the input
// the return_value will then be -1


#include <stdio.h>

#define SIZE 1000


int main(void) {

    int num1;
    printf("scan in 1 integer: ");
    int return_value = scanf("%d", &num1); 
    while (return_value == 1) {            
        printf("you wrote %d\n", num1);
        printf("scan in 1 integer: ");
        return_value = scanf("%d", &num1); 
    }
}