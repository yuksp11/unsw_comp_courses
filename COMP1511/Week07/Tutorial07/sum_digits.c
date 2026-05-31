#include <stdio.h>

int maind(void) {
    int c =  getchar();
    int num_digits = 0;
    int sum = 0;
    
    //Scan in characters until EOF
    while (c != EOF) {
        //If we find a digits, increment our counter
        if (c >= '0' && c <= '9') {
            //Shift to get the integer value
            int actual_value = c -'0';
            //Increment sum as well
            sum += actual_value;
            num_digits++;
        }
        c = getchar();
    }

    printf("Input contained %d digits which summed to %d\n", num_digits, sum);
    return 0;
}