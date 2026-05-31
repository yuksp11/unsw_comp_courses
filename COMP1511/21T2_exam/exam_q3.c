// exam_q3.c
//
// This program was written by z5324137
// on 18 Aug 2021

#include <stdio.h>

#define MAX_INTEGERS 10000

int main(void) {
  
    int array[MAX_INTEGERS] = {};
    int scan;
    int i = 0;
    while (scanf("%d", &scan) == 1 && scan != 0) {

        array[i] = scan;
        i++;

    }
    int j = 0;
    // where i is the length of the formed array.
    // printing out the even index
    while (j < i) {

        if (j%2 == 0) {
            printf("%d ", array[j]);
        }

        j++;
    }
    int k = 0;
    // where i is the length of the formed array.
    // printing out the odd index
    while (k < i) {

        if (k%2 != 0) {
            printf("%d ", array[k]);
        }

        k++;
    }
    printf("\n");
    
}
