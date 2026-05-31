#include <stdio.h>

void change_colour(int *red, int *green, int *blue);

int main(void) {
    int red = 0;
    int green = 0;
    int blue = 0;
    
    printf("RGB Value: ");
    scanf(" %d %d %d", &red, &green, &blue);
    
    change_colour(&red, &green, &blue);
    
    printf("Shifted RGB Value: %d %d %d\n", red, green , blue);
    
    return 0;
}

void change_colour(int *red, int *green, int *blue) {
    int old_red = *red;
    int old_green = *green;
    int old_blue = *blue;

    *green = old_red;
    *blue = old_green;
    *red = old_blue;
}