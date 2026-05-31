#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
/**
 * given a `UTF-8` encoded string,
 * return a new string that is only
 * the characters within the provided range.
 *
 * Note:
 * `range_start` is INCLUSIVE
 * `range_end`   is EXCLUSIVE
 *
 * eg:
 * "hello world", 0, 5
 * would return "hello"
 *
 * "🍓🍇🍈🍍🍐", 2, 5
 * would return "🍈🍍🍐"
**/


int utf8_width(char *string) {
	uint8_t byte = *string;
	if ((byte & 0b10000000) == 0b00000000) return 1;
	else if ((byte & 0b11100000) == 0b11000000) return 2;
	else if ((byte & 0b11110000) == 0b11100000) return 3;
	else if ((byte & 0b11111000) == 0b11110000) return 4;
	else {
        fprintf(stderr, "Invalid UTF-8 codepoint\n");
        exit(1);
    }
}

char *_22t2final_q6(char *utf8_string, unsigned int range_start, unsigned int range_end) {
	char *new_string = calloc(strlen(utf8_string) + 1, sizeof(char));
	
	size_t ch = 0;
	// cond: not null terminator and haven't reached range_end yet
	for (size_t i = 0; utf8_string[i] && ch < range_end;) {
		// get byte width of current character
		int size =  utf8_width(utf8_string + i);
		if (ch >= range_start) {
			// memcpy(dest, src, bytes)
			// strlen(new_string) finds how many bytes have been written so far
			// adding that to new_string gives a pointer to the end of what's been written
			// src: pointer to the current character in the original string
			memcpy(new_string + strlen(new_string), utf8_string + i, size);
		}
		ch++;
		i += size;
	}

	return new_string;
}
