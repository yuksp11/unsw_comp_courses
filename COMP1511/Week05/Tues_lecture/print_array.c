#include <stdio.h>

#define LENGTH 6

void print_fixed_size_array(int array[LENGTH]);
void print_any_size_array(int array[], int size);
void print_array_until_marker(int array[]);

int main(void) {
    int a[LENGTH] = { 1, 2, 4, 8, 16, 32 };

    print_fixed_size_array(a);
    print_any_size_array(a, LENGTH);

    int b[LENGTH + 1] = { 1, 2, 4, 8, 16, 32, -1};
    print_array_until_marker(b);
    return 0;
}


// print an array containing LENGTH elements
void print_fixed_size_array(int array[LENGTH]) {
    int i = 0;
    while (i < LENGTH) {
        printf("%d\n", array[i]);
        i++;
    }
}


// print size elements of array
void print_any_size_array(int array[], int size) {
    int i = 0;
    while (i < size) {
        printf("%d\n", array[i]);
        i++;
    }
}


// print array elements until element containing -1 reached
void print_array_until_marker(int array[]) {
    int i = 0;
    while (array[i] != -1) {
        printf("%d\n", array[i]);
        i++;
    }
}