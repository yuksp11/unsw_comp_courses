#include <stdio.h>

#define STOP_NUMBER 100

int main(int argc, char *argv[]) {
    int monkey = 1;
    int i = 0;
    while (i < STOP_NUMBER) {
        monkey += i;
    i++;
    }
    printf("Total is: %d\n", monkey);
}