// Abstract Data Type Stack demo
// Marc Chee, April 2021

// This file describes the interface to a stack of ints
// It must be included in other code files to be of use

// ======================================================
// The type "Stack" refers to a stack_internals pointer.
// In other files, programs can use Stack, but they will
// not get direct access to the stack's internal workings
// nor will they know exactly what they are

// ======================================================
// These functions are the only way external code can
// manipulate a stack.

// Stack type hides the struct that it is implemented as
typedef struct stack_internals *Stack;

// create a new empty stack
// you must call stack_free to free memory

// functions to create and destroy stacks
Stack stack_create();
void stack_free(Stack s);

// Add and remove items from stacks
void stack_push(Stack s, int item);

// Removing the item returns the top item for use
int stack_pop(Stack s);

// Check on the size of the stack
int stack_size(Stack s);