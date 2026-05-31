// Create a struct
// struct_create should take two integers as input
// and return a pointer to a struct numbers variable 
// that it has created. Its first input should be
// stored in the first field and its second input
// should be stored in the second field.
// Created by
// Yuktha Sri Pathi (z5324137)
// Created on 25 July 2021

#include <stdio.h>
#include <stdlib.h>

// Do not edit this struct. You may use it exactly as it is
// but you cannot make changes to it
struct numbers {
    int first;
    int second;
};

// create an instance of the struct and return a pointer to it
struct numbers *struct_create(int a, int b) {
    struct numbers *n = malloc(sizeof(struct numbers));
    // a in the first field
    n->first = a;
    // b in the second field
    n->second = b;
    
    return n;
}

// This is a simple main function which could be used
// to test your struct_create function.
// It will not be marked.
// Only your struct_create function will be marked.

int main(void) {
    int first = 1;
    int second = 2;
    
    struct numbers* n = struct_create(first, second);
    
    printf("%d, %d\n", n->first, n->second);
    return 0;
}