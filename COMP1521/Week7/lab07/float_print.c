// Print out a float.

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>

#include "floats.h"

float_components_t float_bits(uint32_t f) {
    float_components_t result;
    result.sign     = (f & 0x80000000) >> 31;
    result.exponent = (f & 0x7F800000) >> 23;
    result.fraction = (f & 0x007FFFFF);
    return result;
}

int is_nan(float_components_t f) {
    return (f.exponent == 0xFF) && (f.fraction != 0);
}

int is_positive_infinity(float_components_t f) {
    return (f.sign == 0) && (f.exponent == 0xFF) && (f.fraction == 0);
}

int is_negative_infinity(float_components_t f) {
    return (f.sign == 1) && (f.exponent == 0xFF) && (f.fraction == 0);
}

int is_zero(float_components_t f) {
    return (f.exponent == 0) && (f.fraction == 0);
}

// prints a non-negative integer, returns number of digits printed
static int print_int(long long n) {
    if (n == 0) {
        putchar('0');
        return 1;
    }
    char buf[20];
    int digits = 0;
    while (n > 0) {
        buf[digits++] = '0' + (n % 10);
        n /= 10;
    }
    // buf is reversed, print backwards
    for (int i = digits - 1; i >= 0; i--) {
        putchar(buf[i]);
    }
    return digits;
}

// raise 10 to a power 
static long long power10(int n) {
    long long result = 1;
    while (n-- > 0) result *= 10;
    return result;
}


//
// float_print is given the bits of a float as a uint32_t
// it prints out the float in the same format as "%.9g\n"
// using only putchar & puts
//
void float_print(uint32_t bits) {
    float_components_t f = float_bits(bits);
 
    // Special cases
    if (is_nan(f)) {
        puts("nan");
        return;
    }
    if (is_positive_infinity(f)) {
        puts("inf");
        return;
    }
    if (is_negative_infinity(f)) {
        puts("-inf");
        return;
    }
    if (is_zero(f)) {
        if (f.sign == 1) puts("-0");  
        else             puts("0");   
        return;
    }
 
    // Print sign
    if (f.sign == 1) {
        putchar('-');
    }
 
    long long significand = (1LL << 23) | (long long)f.fraction;
    int exp2 = (int)f.exponent - 127 - 23;
 
    long long scaled = significand;
    int decimal_exp = 0;
 
    if (exp2 >= 0) {
        // Need to multiply by 2^exp2
        // First multiply: shift left
        while (exp2 > 0) {
            scaled *= 2;
            exp2--;
            // If scaled is getting too big, divide by 10
            while (scaled >= 1000000000000000000LL) {
                scaled /= 10;
                decimal_exp++;
            }
        }
    } else {
        // Need to divide by 2^(-exp2)
        while (exp2 < 0) {
            // Multiply by 10 to maintain precision before dividing by 2
            while (scaled < 100000000000000000LL) {
                scaled *= 10;
                decimal_exp--;
            }
            scaled /= 2;
            exp2++;
        }
    }
 
    // Normalise scaled to exactly 9 significant digits
    while (scaled >= 1000000000LL) {
        // Round as we compress
        scaled = (scaled + 5) / 10;
        decimal_exp++;
    }
    while (scaled > 0 && scaled < 100000000LL) {
        scaled *= 10;
        decimal_exp--;
    }

    int g_exp = decimal_exp + 8;
 
    // Strip trailing zeros
    long long sig = scaled;
    while (sig % 10 == 0 && sig > 0) {
        sig /= 10;
        decimal_exp++;
    }
    // recalculate sig_digits
    int sig_digits = 0;
    long long tmp = sig;
    while (tmp > 0) {
        sig_digits++;
        tmp /= 10;
    }
 
    // %.9g format:
    if (g_exp >= -4 && g_exp <= 8) {
        if (g_exp >= sig_digits - 1) {
            // All digits before decimal point, no decimal needed
            print_int(sig);
            for (int i = 0; i < g_exp - (sig_digits - 1); i++) {
                putchar('0');
            }
        } else if (g_exp >= 0) {
            // Decimal point in the middle
            int before = g_exp + 1;       
            int after  = sig_digits - before;
            long long divisor = power10(after);
            long long int_part  = sig / divisor;
            long long frac_part = sig % divisor;
            print_int(int_part);
            putchar('.');
            char buf[10];
            for (int i = after - 1; i >= 0; i--) {
                buf[i] = '0' + (frac_part % 10);
                frac_part /= 10;
            }
            for (int i = 0; i < after; i++) {
                putchar(buf[i]);
            }
        } else {
            putchar('0');
            putchar('.');
            for (int i = 0; i < -(g_exp + 1); i++) {
                putchar('0');
            }
            print_int(sig);
        }
    } else {
        long long divisor2 = power10(sig_digits - 1);
        long long lead = sig / divisor2;
        long long rest = sig % divisor2;
        print_int(lead);
        if (rest > 0) {
            putchar('.');
            int rest_digits = sig_digits - 1;
            char buf[10];
            for (int i = rest_digits - 1; i >= 0; i--) {
                buf[i] = '0' + (rest % 10);
                rest /= 10;
            }
            for (int i = 0; i < rest_digits; i++) {
                putchar(buf[i]);
            }
        }
        putchar('e');
        if (g_exp >= 0) {
            putchar('+');
        } else {
            putchar('-');
            g_exp = -g_exp;
        }
        if (g_exp < 10) putchar('0');
        print_int(g_exp);
    }
 
    putchar('\n');
}
