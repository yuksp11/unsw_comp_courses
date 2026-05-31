#include <stdio.h>

struct rgb {
    int red;
    int green;
    int blue;
};

void change_colour(struct rgb *colour);

int main(void) {
    struct rgb colour;

    printf("RGB Value: ");
    scanf(" %d %d %d",  &(colour.red), &(colour.green), &(colour.blue));

    change_colour(&colour);

    printf("Shifted RGB Value: %d %d %d\n", colour.red, colour.green, colour.blue);


    return 0;
}

void change_colour(struct rgb *colour) {
    int temp = colour->red;
    colour->red = colour->blue;
    colour->blue = colour->green;
    colour->green = temp;
}
