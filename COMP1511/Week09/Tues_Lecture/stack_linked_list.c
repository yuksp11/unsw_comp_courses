#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

struct stack_internals {
    // pointer at the head of the list
    struct stack_node *head;
};

struct stack_node {
    struct stack_node *next;
    // storing data in the stack
    int data;
};

// Create the stack, intially empty
Stack stack_create() {
    // struct stack_internals *new_stack;
    // only new_stack =
    Stack new_stack = malloc(sizeof (struct stack_internals));
    new_stack->head = NULL;
    return new_stack;
}

// Add an element to the top of the stack
// The top of the stack is the head of the linked list
void stack_push(Stack s, int item) {
    struct stack_node *new_node = malloc(sizeof (struct stack_node));
    new_node->next = s->head;
    new_node->data = item;

    s->head = new_node;
}

// Remove the head (top of the stack) of the list
// return the value that was stored there
int stack_pop(Stack s) {
    // Is the stack empty?
    if (s->head == NULL) {
        printf("Cannot pop from an empty stack.\n");
        // function that stops the whole program
        exit(1);
    }

    // retrieve data from the top of the stack
    int data = s->head->data;

    // remove the head of the stack
    struct stack_node *rem_node = s->head;
    s->head = s->head->next;
    free(rem_node);

    return data;
}

// destory a stack
// looping through each item in a stack
void stack_free(Stack s) {
    struct stack_node *curr = s->head;
    while (curr != NULL) {
        struct stack_node *free_node = curr;
        curr = curr->next;
        free(free_node);
    }
    free(s);
}