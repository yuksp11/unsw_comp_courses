#include <stdio.h>

void printMyString(char myString[6]);

int main(void) {
    char myString[6] = "Hello";

    char otherString[100] = " ";

    printMyString(myString);
    printMyString(otherString);

    return 0;
}

void printMyString(char myString[6]) {

    printf("printMyString is printing %s\n", myString);
}