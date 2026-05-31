#include <stdio.h>

#define N_PRIMES_TO_PRINT 10

int main(void) {
    int n = 2;
    int primes_found = 0;
    while (primes_found < N_PRIMES_TO_PRINT) {
        int n_factors = 0;
        int possible_factor = 2;
        while (possible_factor < n) {
            if (n % possible_factor == 0) {
                n_factors++;
            }
            possible_factor++;
        }
        printf("n is %d n_factors is %d\n", n, n_factors);
        if (n_factors == 0) {
            printf("%d is prime\n", n);
            primes_found++;
        } 
        n++;

        }
    
    return 0;
}