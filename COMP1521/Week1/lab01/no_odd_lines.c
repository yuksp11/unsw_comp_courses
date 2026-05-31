#include <stdio.h>
#include <string.h>

int main(void) {
	char line[1024];
	while (fgets(line, sizeof(line), stdin)) {
		if (strlen(line) % 2 == 0) { // If length is even
			fputs(line, stdout);
		}
	}
	return 0;
}
