// Array Implementation of a Stack

#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

#define MAX_STACK_SIZE 1024

struct stack_internals {
    int stack_data[MAX_STACK_SIZE];
    // how many items on stack
    int top;
};

// Create the stack, starting empty
Stack stack_create() {
    struct stack_internals *new_stack = malloc(sizeof (struct stack_internals));
    new_stack->top = 0;
    return new_stack;
}

// Add an item to the top of the stack (at the index top)
void stack_push(Stack s, int item) {
    if (s->top >= MAX_STACK_SIZE) {
        // we have run out of space for our stack
        printf("Maximum stack has overflowed, cannot push.\n");
        exit(2);
    }
    // assigning the index at the top of the stack
    // to be the new 'item'
    s->stack_data[s->top] = item;
    // add one to the count
    // to keep track of where the top is
    // with an int
    s->top++;
}

// Pop an item by reading the item in index top-1
// Move the top down one.
int stack_pop(Stack s) {
    if (s->top <= 0) {
        // No elements in the stack
        printf("Cannot pop from an empty stack.\n");
        exit(1);
    }
    // reduce the counter by one
    s->top--;
    // return whatever is in the top of the 
    // stack previously
    return s->stack_data[s->top];
}

void stack_free(Stack s) {
    free(s);
}