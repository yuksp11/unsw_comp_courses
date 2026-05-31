// Reads a line from its input then reads 
// an integer n from its input.
// It should write the character in position n from the line
// in the format given in the examples.
// Your program should then exit - 
// it should not read more lines.
// By Yuktha Sri Pathi (z5324137)

#include <stdio.h>

int main(void) {
    char line[256];
    fgets(line, 256, stdin);

    int character_position;
    scanf("%d", &character_position);

    int character = line[character_position];

    printf("The character in position %d is '", character_position);
    putchar(character);
    printf("'\n");

    return 0;
}

