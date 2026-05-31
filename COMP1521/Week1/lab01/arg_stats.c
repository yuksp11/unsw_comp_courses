#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	if (argc == 1) {
		printf("Usage: %s NUMBER [NUMBER ...]\n", argv[0]);
	} 
	
	else {

		int min = atoi(argv[1]);
		int max = atoi(argv[1]);
		int sum = 0;
		int product = 1;

		for (int i = 1; i < argc; i++) {
			int num = atoi(argv[i]);
			sum += num;
			product *= num;
			// comparing the numbers to determine max and min
			if (num < min) {
				min = num;
			} if (num > max) {
				max = num;
			}
		}

		printf("MIN:  %d\n", min);
		printf("MAX:  %d\n", max);
		printf("SUM:  %d\n", sum);
		printf("PROD: %d\n", product);
		printf("MEAN: %d\n", sum / (argc - 1));
	}
	
	return 0;
}
