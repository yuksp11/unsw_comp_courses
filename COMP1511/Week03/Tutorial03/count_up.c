#include <stdio.h>

int main(void) { 
    // 1. Initialisation stage (counter = 1)
    // 2. On going stage (counter <= 42)
    // 3. Ending stage (counter > 42)

    int n, counter = 1, increment;
    printf("Enter finish: ");
    scanf("%d", &n);
    printf("Enter increment: ");
    scanf("%d", &increment);
    while (counter <= n) {
    
        printf("%d\n",counter);
        counter = counter + increment;
    }

    return 0;

}

// int counter = 1;
// while (counter <= n) { -> have to satisfy this and
//  if (counter % 3 == 0) { -> this condition to print
//      printf("%d\n", counter); 
//      counter++
//}