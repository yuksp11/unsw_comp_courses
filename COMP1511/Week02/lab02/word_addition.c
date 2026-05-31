// Word Addition
// Asks for 2 integers and displays the sum of the integers
// Numbers between  zero and ten should appear as words (negative inclued)
// by YUKTHA SRI PATHI (z5324137)
// 9 June 2021

#include <stdio.h>

int main(void) {
    int number_1, number_2, sum;
    printf("Please enter two integers: ");
    scanf("%d %d", &number_1, &number_2);
    if (number_1 == 0) {
        printf("zero");
    } else if (number_1 == 1) {
        printf("one");
    } else if (number_1 == 2) {
        printf("two");
    } else if (number_1 == 3) {
        printf("three");
    } else if (number_1 == 4) {
        printf("four");
    } else if (number_1 == 5) {
        printf("five");
    } else if (number_1 == 6) {
        printf("six");
    } else if (number_1 == 7) {
        printf("seven");
    } else if (number_1 == 8) {
        printf("eight");
    } else if (number_1 == 9) {
        printf("nine");
    } else if (number_1 == 10) {
        printf("ten");
    } else if (number_1 == -1) {
        printf("negative one");
    } else if (number_1 == -2) {
        printf("negative two");
    } else if (number_1 == -3) {
        printf("negative three");
    } else if (number_1 == -4) {
        printf("negative four");
    } else if (number_1 == -5) {
        printf("negative five");
    } else if (number_1 == -6) {
        printf("negative six");
    } else if (number_1 == -7) {
        printf("negative seven");
    } else if (number_1 == -8) {
        printf("negative eight");
    } else if (number_1 == -9) {
        printf("negative nine");
    } else if (number_1 == -10) {
        printf("negative ten");
    } else { 
        printf("%d", number_1);
    }
    printf(" + ");
    if (number_2 == 0) {
        printf("zero");
    } else if (number_2 == 1) {
        printf("one");
    } else if (number_2 == 2) {
        printf("two");
    } else if (number_2 == 3) {
        printf("three");
    } else if (number_2 == 4) {
        printf("four");
    } else if (number_2 == 5) {
        printf("five");
    } else if (number_2 == 6) {
        printf("six");
    } else if (number_2 == 7) {
        printf("seven");
    } else if (number_2 == 8) {
        printf("eight");
    } else if (number_2 == 9) {
        printf("nine");
    } else if (number_2 == 10) {
        printf("ten");
    } else if (number_2 == -1) {
        printf("negative one");
    } else if (number_2 == -2) {
        printf("negative two");
    } else if (number_2 == -3) {
        printf("negative three");
    } else if (number_2 == -4) {
        printf("negative four");
    } else if (number_2 == -5) {
        printf("negative five");
    } else if (number_2 == -6) {
        printf("negative six");
    } else if (number_2 == -7) {
        printf("negative seven");
    } else if (number_2 == -8) {
        printf("negative eight");
    } else if (number_2 == -9) {
        printf("negative nine");
    } else if (number_2 == -10) {
        printf("negative ten");
    } else { 
        printf("%d", number_2);
    }
    printf(" = ");
    sum = number_1 + number_2;
    if (sum == 0) {
        printf("zero\n");
    } else if (sum == 1) {
        printf("one\n");
    } else if (sum == 2) {
        printf("two\n");
    } else if (sum == 3) {
        printf("three\n");
    } else if (sum == 4) {
        printf("four\n");
    } else if (sum == 5) {
        printf("five\n");
    } else if (sum == 6) {
        printf("six\n");
    } else if (sum == 7) {
        printf("seven\n");
    } else if (sum == 8) {
        printf("eight\n");
    } else if (sum == 9) {
        printf("nine\n");
    } else if (sum == 10) {
        printf("ten\n");
    } else if (sum == -1) {
        printf("negative one\n");
    } else if (sum == -2) {
        printf("negative two\n");
    } else if (sum == -3) {
        printf("negative three\n");
    } else if (sum == -4) {
        printf("negative four\n");
    } else if (sum == -5) {
        printf("negative five\n");
    } else if (sum == -6) {
        printf("negative six\n");
    } else if (sum == -7) {
        printf("negative seven\n");
    } else if (sum == -8) {
        printf("negative eight\n");
    } else if (sum == -9) {
        printf("negative nine\n");
    } else if (sum == -10) {
        printf("negative ten\n");
    } else { 
        printf("%d\n", sum);
    }


    


    return 0;
}

    