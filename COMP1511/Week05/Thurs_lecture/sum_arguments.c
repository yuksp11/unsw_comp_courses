// Convert command-line arguments to integers and print their sum.
// No check is made that the command-line arguments are actually integers.
// See strtol for a more powerful library function which would allow checking.

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    int sum = 0;
    int argument = 1;
    while (argument < argc) {

        // convert string to integer
        // string to integer
        // stores the integer in the variable n
        int n = atoi(argv[argument]);

        // you could use `strtol` instead of `atoi` like this
        // int n = strtol(argv[argument], NULL, 10);

        // adds the integers converted from the arguments
        sum = sum + n;
        // increments the arguments to loop till 
        // all the arguments are converted to integers
        argument= argument + 1;
    }
    printf("Total is %d\n", sum);

    return 0;
}