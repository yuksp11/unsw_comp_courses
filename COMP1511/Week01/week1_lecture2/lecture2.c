//program using variables from WEEK1 Lecture 2

#include <stdio.h>


int main(void){
    double farenheit;
    printf("Enter temperature in farenheit:");
    scanf("%lf",&farenheit);
    double celsius;
    celsius = 5.0/9.0 * (farenheit - 32);
    printf("The temperature in celsius is %lf\n", celsius);
    return 0;
}


