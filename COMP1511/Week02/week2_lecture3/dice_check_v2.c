// success (higher or equal)
// or failure (lower)


#include <stdio.h>

#define SECRET_TARGET 7
#define MAX_DIE 6
#define MIN_DIE 1

int main(void) {
    int die_one;
    int die_two;

    // we start by asking the user for their dice rolls
    printf("Please enter your first die roll: ");
    // then read in a number they type in the terminal
    scanf("%d", &die_one);
    
    if (die_one < MIN_DIE || die_one > MAX_DIE) {
        die_one = die_one % MAX_DIE;
        if (die_one < MIN_DIE) {
            die_one = MAX_DIE;
        }
    }
    printf("die_one = %d\n", die_one);
    
    // repeat for the second die
    printf("Please enter your second die roll: ");
    scanf("%d", &die_two);

    // calculate the total and report it
    int total = die_one + die_two;
    printf("Your total roll is: %d\n ", total);

    // Now test against the secret number
    if (total >= SECRET_TARGET) {
        // success
        printf("Skill roll succeeded!\n");
    } else {
        // the same as total < SECRET TARGET
        // but we don't have to test it because
        // we've already checked all other
        // possibilities
        printf("Skill roll failed!\n");
    }

    return 0;
}
