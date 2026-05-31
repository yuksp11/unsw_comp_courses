
#include <stdio.h>

int main(void) {

    int num = 1;
    printf("num os %d\n", num);
    printf("location of num is %p\n", &num); // stored as a location

    // the location of a specific variable
    int *yukthas_house = &num; // assign it to something of the same type
    printf("location of yukthas_house is %p\n", yukthas_house); 
    // setting yukthas_house to where num's house is ^

    *yukthas_house = 4;
    printf("setting *yukthas_house to be 4\n");
    printf("num is %d\n", num);

    /*

    num is of type (int)
    &num is of type (int *)

    yukthas_house is of type (int *)
    *yukthas_house is of type (int)

    */

   int x = 3;
   add_three(x);
   printf("x is %d\n", x);

   int y = 3;
   add_three_pointer(&y);
   printf("y is %d\n", y);


    return 0;
}

void add_three_pointer(int *y) {
    *y = *y + 3;

}

int add_three(int x) {
    return x + 3;
}
