// COMP1521 22T3 ... final exam, question 7

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int utf8_width(char byte) {
	if ((byte & 0b10000000) == 0b00000000) return 1;
	else if ((byte & 0b11100000) == 0b11000000) return 2;
	else if ((byte & 0b11110000) == 0b11100000) return 3;
	else if ((byte & 0b11111000) == 0b11110000) return 4;
	else {
        return 0;
    }
}

char *_22t3final_q7(char *str) {
    char *new_str = malloc(strlen(str) + 1);
    int current_index = 0;

    for (int i = 0; i < strlen(str); i++) {
        int expected_size = utf8_width(str[i]);
        if (expected_size == 0) {
            new_str[current_index] = '?';
            current_index++;
        } else {
            int valid = true;
            for (int j = 1; j < expected_size; j++) {
                if ((str[i + j] & 0b11000000) != 0b10000000) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                strncpy(new_str + current_index, str + i, expected_size);
                current_index += expected_size;
            } else {
                new_str[current_index] = '?';
                current_index++;
            }

            i += expected_size - 1;
        }

    }


    new_str[current_index] = '\0';
    return new_str;
}



