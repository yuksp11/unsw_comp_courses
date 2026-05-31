#include <stdio.h>

int main(void) { 

    int n;
    printf("Enter finish: ");
    scanf("%d", &n);
    
    // 1. Initialisation stage (counter = 1)
    // 2. On going stage (counter <= 42)
    // 3. Ending stage (counter > 42)

    int product = 0;
    int counter = 1;
    
    while (counter <= n) {
    
        printf("%d\n",counter);
        product = product * counter
        counter += 1;
    }

    return 0;

}