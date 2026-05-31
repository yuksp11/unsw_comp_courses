#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <ctype.h>
#include <string.h>

//
// Store an arbitray length Binary Coded Decimal number
// bcd points to an array of size n_bcd
// each array element contains 1 decimal digit
//

typedef struct big_bcd {
    unsigned char *bcd;
    int n_bcd;
} big_bcd_t;

void bcd_print(big_bcd_t *number);
void bcd_free(big_bcd_t *number);
big_bcd_t *bcd_from_string(char *string);

big_bcd_t *expression(char ***tokens);
big_bcd_t *term(char ***tokens);

int main(int argc, char *argv[]) {
    char **tokens = argv + 1;

    // tokens points in turn to each of the elements of argv
    // as the expression is evaluated.

    if (*tokens) {
        big_bcd_t *result = expression(&tokens);
        bcd_print(result);
        printf("\n");
        bcd_free(result);
    }

    return 0;
}


// DO NOT CHANGE THE CODE ABOVE HERE
    

big_bcd_t *bcd_add(big_bcd_t *x, big_bcd_t *y) {

    int max = (x->n_bcd > y->n_bcd) ? x->n_bcd : y->n_bcd;

    big_bcd_t *res = malloc(sizeof *res);
    assert(res);
    res->bcd = malloc((max + 1) * sizeof(unsigned char));
    assert(res->bcd);

    int carry = 0, i;
    for (i = 0; i < max; i++) {
        int dx = (i < x->n_bcd) ? x->bcd[i] : 0;
        int dy = (i < y->n_bcd) ? y->bcd[i] : 0;
        int sum = dx + dy + carry;
        res->bcd[i] = sum % 10;
        carry = sum / 10;
    }
    if (carry) res->bcd[i++] = carry;
    res->n_bcd = i;
    return res;
}

big_bcd_t *bcd_subtract(big_bcd_t *x, big_bcd_t *y) {
    
    int max = x->n_bcd;
    big_bcd_t *res = malloc(sizeof *res);
    assert(res);
    res->bcd = malloc(max * sizeof(unsigned char));
    assert(res->bcd);

    int borrow = 0, i;
    for (i = 0; i < max; i++) {
        int dx = x->bcd[i];
        int dy = (i < y->n_bcd) ? y->bcd[i] : 0;
        int diff = dx - dy - borrow;
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        res->bcd[i] = diff;
    }

    // remove leading zeros
    for (i = max - 1; i > 0 && res->bcd[i] == 0; i--);
    res->n_bcd = i + 1;
    return res;
}

big_bcd_t *bcd_multiply(big_bcd_t *x, big_bcd_t *y) {

    int n = x->n_bcd + y->n_bcd;
    big_bcd_t *res = malloc(sizeof *res);
    assert(res);
    res->bcd = calloc(n, sizeof(unsigned char));
    assert(res->bcd);

    for (int i = 0; i < x->n_bcd; i++) {
        int carry = 0;
        for (int j = 0; j < y->n_bcd; j++) {
            int sum = x->bcd[i] * y->bcd[j] + res->bcd[i + j] + carry;
            res->bcd[i + j] = sum % 10;
            carry = sum / 10;
        }
        res->bcd[i + y->n_bcd] = carry;
    }

    // remove leading zeros
    int k = n - 1;
    while (k > 0 && res->bcd[k] == 0) k--;
    res->n_bcd = k + 1;
    return res;
}

big_bcd_t *bcd_divide(big_bcd_t *x, big_bcd_t *y) {
    assert(y->n_bcd > 0);

    big_bcd_t *res = malloc(sizeof *res);
    assert(res);
    res->bcd = calloc(x->n_bcd, sizeof(unsigned char));
    assert(res->bcd);
    res->n_bcd = x->n_bcd;

    // remainder needs enough space to hold y->n_bcd + 1 digits max
    int rem_size = y->n_bcd + 2;
    big_bcd_t *remainder = malloc(sizeof *remainder);
    assert(remainder);
    remainder->bcd = calloc(rem_size, sizeof(unsigned char));
    assert(remainder->bcd);
    remainder->n_bcd = 0;

    for (int i = x->n_bcd - 1; i >= 0; i--) {
        // shift remainder left by 1 digit and bring down next digit of x
        for (int j = remainder->n_bcd; j > 0; j--)
            remainder->bcd[j] = remainder->bcd[j - 1];
        remainder->bcd[0] = x->bcd[i];
        if (remainder->n_bcd > 0 || x->bcd[i] != 0)
            remainder->n_bcd++;

        // count how many times y goes into remainder
        int q = 0;
        while (1) {
            // check remainder < y
            if (remainder->n_bcd < y->n_bcd) break;
            if (remainder->n_bcd == y->n_bcd) {
                int cmp = 0;
                for (int k = y->n_bcd - 1; k >= 0; k--) {
                    if (remainder->bcd[k] > y->bcd[k]) { cmp = 1; break; }
                    if (remainder->bcd[k] < y->bcd[k]) { cmp = -1; break; }
                }
                if (cmp < 0) break;
            }

            // subtract y from remainder in place
            int borrow = 0;
            for (int k = 0; k < remainder->n_bcd; k++) {
                int dy = (k < y->n_bcd) ? y->bcd[k] : 0;
                int diff = remainder->bcd[k] - dy - borrow;
                if (diff < 0) { diff += 10; borrow = 1; }
                else borrow = 0;
                remainder->bcd[k] = diff;
            }
            // trim leading zeros from remainder
            while (remainder->n_bcd > 0 && remainder->bcd[remainder->n_bcd - 1] == 0)
                remainder->n_bcd--;

            q++;
        }
        res->bcd[i] = q;
    }

    // trim leading zeros from result
    int k = x->n_bcd - 1;
    while (k > 0 && res->bcd[k] == 0) k--;
    res->n_bcd = k + 1;

    bcd_free(remainder);
    return res;
}


// DO NOT CHANGE THE CODE BELOW HERE


// print a big_bcd_t number
void bcd_print(big_bcd_t *number) {
    // if you get an error here your bcd_arithmetic is returning an invalid big_bcd_t
    assert(number->n_bcd > 0);
    for (int i = number->n_bcd - 1; i >= 0; i--) {
        putchar(number->bcd[i] + '0');
    }
}


// DO NOT CHANGE THE CODE BELOW HERE

// free storage for big_bcd_t number
void bcd_free(big_bcd_t *number) {
    // if you get an error here your bcd_arithmetic is returning an invalid big_bcd_t
    // or it is calling free for the numbers it is given
    free(number->bcd);
    free(number);
}

// convert a string to a big_bcd_t number
big_bcd_t *bcd_from_string(char *string) {
    big_bcd_t *number = malloc(sizeof *number);
    assert(number);

    int n_digits = strlen(string);
    assert(n_digits);
    number->n_bcd = n_digits;

    number->bcd = malloc(n_digits * sizeof number->bcd[0]);
    assert(number->bcd);

    for (int i = 0; i < n_digits; i++) {
        int digit = string[n_digits - i - 1];
        assert(isdigit(digit));
        number->bcd[i] = digit - '0';
    }

    return number;
}


// simple recursive descent evaluator for  big_bcd_t expressions
big_bcd_t *expression(char ***tokens) {

    big_bcd_t *left = term(tokens);
    assert(left);

    if (!**tokens|| (***tokens != '+' && ***tokens != '-')) {
        return left;
    }

    char *operator = **tokens;
    (*tokens)++;

    big_bcd_t *right = expression(tokens);
    assert(right);

    big_bcd_t *result;
    if (operator[0] == '+') {
        result = bcd_add(left, right);
    } else {
        assert(operator[0] == '-');
        result = bcd_subtract(left, right);
    }
    assert(result);

    bcd_free(left);
    bcd_free(right);
    return result;
}


// evaluate a term of a big_bcd_t expression
big_bcd_t *term(char ***tokens) {

    big_bcd_t *left = bcd_from_string(**tokens);
    assert(left);
    (*tokens)++;

    if (!**tokens || (***tokens != '*' && ***tokens != '/')) {
        return left;
    }

    char *operator = **tokens;
    (*tokens)++;

    big_bcd_t *right = term(tokens);
    assert(right);

    big_bcd_t *result;
    if (operator[0] == '*') {
        result = bcd_multiply(left, right);
    } else {
        result = bcd_divide(left, right);
    }
    assert(result);

    bcd_free(left);
    bcd_free(right);
    return result;
}
