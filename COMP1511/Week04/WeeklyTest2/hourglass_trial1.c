// Print an Hourglass
// enter an integer n
// prints an nxn pattern containing an hourglass
// hourglass will contain positive integers that decrease from the middle
// , all surrounded by hyphens "-"
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int size;
    printf("Please enter a size: ");
    scanf("%d", &size);
    
    int row = 1; 
    int num1 = 1;
    //int start_counter1 = 1;
    //int end_counter1 = 1;
    int num2 = ((size-1)/2)-1;
    //int start_counter2 = 

    while ( row <= size ) {
        int column = 1;
        while (column <= size ) { 
            if ( row >= 2 && row <= (size - 1)/2 ) {
                if ( column >= 2 && row <= (size - 1)/2 ) {
                    printf("%d", num1);                    
                } else if ( row > (size - 1)/2 && row <= (size-1) ) {
                    printf("%d", num2);
                }  
            } else {
                printf("-");  
            } 
             
            column += 1;
        }   
            num1++;
            num2--;
            //start_counter1++;
            //end_counter1--;
            row += 1; 
            printf("\n"); 
    }
    return 0;
}
    

