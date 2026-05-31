#include <stdio.h>

#define ARRAY_LEN 5

int array[ARRAY_LEN] = {4, 73, 12, 55, 9};

int main(void) {
    int i = 0;
loop_print_array:
	if (i >= ARRAY_LEN) goto loop_print_array_end;
    
	printf("%d", array[i]);
    putchar(' ');
    i++;

	goto loop_print_array;
loop_print_array_end:  

	putchar('\n');
	
    return 0;
}