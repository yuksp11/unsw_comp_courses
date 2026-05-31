// Ordering Three Integers Without If Statements and With Only 3 Variables
// Reads 3 integers and prints them from smallest to largest
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>
#include <stdio.h>

int main (int argc, char * argv[]) {
    int x1, x2, x3;
    printf("Enter 3 numbers: ");
    scanf("%d %d %d", &x1, &x2, &x3);
    
    
    (x1 < x2) & (x1 < x3) & (x2 < x3) && printf("%d\n%d\n%d\n", x1, x2, x3);
    (x1 < x2) & (x1 < x3) & (x2 >= x3) && printf("%d\n%d\n%d\n", x1, x3, x2);
    (x1 < x2) & (x1 >= x3) & printf("%d\n%d\n%d\n", x3, x1, x2);
    
    (x1 >= x2) & (x2 < x3) & (x1 < x3) && printf("%d\n%d\n%d\n", x2, x1, x3);
    (x1 >= x2) & (x2 < x3) & (x1 >= x3) && printf("%d\n%d\n%d\n", x2, x3, x1);
    (x1 >= x2) && (x2 >= x3) && printf("%d\n%d\n%d\n", x3, x2, x1);

    return 0;
}