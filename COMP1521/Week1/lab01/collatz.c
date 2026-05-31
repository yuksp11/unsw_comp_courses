#include <stdio.h>
#include <stdlib.h>

// make a function for recursion, replacing the while loop
void collatz(int num) {
	printf("%d\n", num);
	if (num == 1) {
		return;
	}
	// if even number
	if (num % 2 == 0) {
		collatz(num / 2);
	} else {
		collatz(num * 3 + 1);
	}
}

int main(int argc, char *argv[])
{
	if (argc == 1) {
		printf("Usage: %s NUMBER\n", argv[0]);
	} else {
		int num = atoi(argv[1]);
		collatz(num);
	}
	return EXIT_SUCCESS;
}
