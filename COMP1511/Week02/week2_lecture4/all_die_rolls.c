#include <stdio.h>

// die faces assumed numbered 1..n

int main(void) {
    int die_one_sides;
    int die_two_sides;
    int target;

    printf("Dice 1 sides: ");
    scanf("%d", &die_one_sides);
    printf("Dice 2 sides: ");
    scanf("%d", &dice_two_sides);
    printf("Target: ");
    scanf("%d", &target);

    int total_dice_rolls = 0;
    int successful_dice_rolls = 0;

    int die1 = 1;
    while (die1 <= die_one_sides) {
        int die2 = 1;
        while (die2 <= die_two_sides) {
            int total = die1 + die2;
            if (total ==  target) {
                successful_dice_rolls++;
                printf("%d %d total %d\n", die1, die2, total);

            }
            total_die_rolls++;
            die2++;

        }
        die1++;
    }

    printf("%d in %d rolls successful ", successful_dice_rolls, total_dice_rolls);
    int percentage = (100 * successful_dice_rolls) /  total_dice_rolls ;
    printf("which is %d%%n", percentage);

    return 0;

}