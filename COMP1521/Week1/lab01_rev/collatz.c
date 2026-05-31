#include <stdio.h>
#include <stdlib.h>

void collatz(int);

int main(int argc, char *argv[])
{
	if (argc != 2) {
		printf("Usage: %s NUMBER", argv[0]);
		return EXIT_FAILURE;
	}

	collatz(atoi(argv[1]));

	return EXIT_SUCCESS;
}


void collatz(int n) {
	printf("%d\n", n);
	if (n == 1) {
		return;
	} else if (n % 2 == 1) {
		collatz((3 * n) + 1);
	}  else {
		collatz(n/2);
	}
}