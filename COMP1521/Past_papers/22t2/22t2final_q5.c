// COMP1521 22T2 ... final exam, question 5
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>

void print_bytes(FILE *file, long n) {
	// positive case: prints first n bytes
	if (n >= 0) {
		int c;
		int i = 0;
		while ((c = fgetc(file)) != EOF && i < n) {
			fputc(c, stdout);
			i++;
		}

	} else { // negative case: prints all but the last n bytes
		n = labs(n);
		struct stat s;
		fstat(fileno(file), &s);
		int size = s.st_size;
		int c;
		int i = 0;
		while ((c = fgetc(file)) != EOF && i < (size - n)) {
			fputc(c, stdout);
			i++;
		}
	}

}
