// Scan in indicies and replace corresponding elements
// scan in indices until EOF
// then print out a one dimensional array which has 36 '0's
// except at the given indices it has a '1'
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

void print_array(int array[], int size);

int main(void) {
    int num1;
    // when i type "control D", it ends the input
    int array[36] = {0}; // defining that array[36] is full of 36 0s
    
    // storing the computer return value of 1 into a variable when an integer is successfully scanned
    int return_value = scanf("%d", &num1); 
    while (return_value == 1) {  // runs while an integer is successfully scanned
        array[num1] = 1; // the integer scanned gets stored as the index of the array and this is = 1
        return_value = scanf("%d", &num1); // asks to enter another num 
                                          // this will then be stored as another array index in the next loop
    }

    print_array(array, 36);


}

void print_array(int array[], int size) { // function that prints the array
    int i=0;
    while (i<size) { // can be used to define an array of any size
        printf("%d", array[i]); // it will print the array[num1] scanned as 1s and the rest will be 0s
        i++;
    }
    printf("\n");

    return;
}
