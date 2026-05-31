#include <stdio.h>

#define ARRAY_LEN 5

char array[ARRAY_LEN] = {'h', 'e', 'l', 'l', 'o'};

int main(void) {
    int i = 0; 

loop_print_array:
    if (i >= ARRAY_LEN) goto loop_print_array_end;
    putchar(array[i]);
    i++;
    goto loop_print_array;
loop_print_array_end:    

    putchar('\n');
    return 0;
}

/*
int main(void) {
    int i = 0;
    while (i < ARRAY_LEN){
        putchar(array[i]);
        i++
    } 
    
    putchar('\n');
    return 0;
}
*/