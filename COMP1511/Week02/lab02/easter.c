// Easter
// allows the user to enter a year
// then calculates the date of Easter Sunday for that year
// by YUKTHA SRI PATHI (z5324137)
// 9 June 2021

#include <stdio.h>

int main(void) {
    int year, a, b, c, d, e, f, g, h, i, k, l, m, p, month_number, easter_date;
    printf("Enter year: ");
    scanf("%d", &year);
    a = year % 19;
    b = year / 100;
    c = year % 100;
    d = b/4;
    e = b%4;
    f = (b+8)/25;
    g = (b-f+1)/3;
    h = (19*a+b-d-g+15)%30;
    i = c/4;
    k = c%4;
    l = (32+2*e+2*i-h-k)%7;
    m = (a+11*h+22*l)/451;
    month_number = (h+l-7*m+114)/31;
    if (month_number == 3) {
        printf("Easter is March");
    } else if (month_number == 4) {
        printf("Easter is April");
    }
    p=(h+l-7*m+114)%31;
    easter_date = p+1;     //date in Easter Month
    printf(" %d in %d.\n", easter_date, year);

    return 0;
}
    