#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(void) {
	int letter;
	while((letter = getchar()) != EOF) {
		if (isupper(letter)) {
			putchar(tolower(letter));
		} else {
			putchar(letter);
		}
	}
	return 0;
}