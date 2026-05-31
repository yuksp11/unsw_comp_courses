#include <stdio.h>

int calculate_distance_squared(int a, int b); // warning the C compiler that I am introducing 
                                             // a new function
int main(void) {

    int x = 4;
    int y = 5;

    int sd = calculate_distance_squared(x,y); // calling the function that i have written below

    printf("%d\n", sd);

    return 0;

}

int calculate_distance_squared(int a, int b) {
    printf("%d\n", x);
    int difference = a - b;
    int square_difference =  difference * difference;

    return square_difference;
}

