#include <stdio.h>

#include "stack.h"

int main(void) {
    Stack deck = stack_create();
    int card = 42;
    printf("Pushing %d on top of the deck.\n", card);
    stack_push(deck, card);
    card = 37;
    printf("Pushing %d on top of the deck.\n", card);
    stack_push(deck, card);
    card = 13;
    printf("Pushing %d on top of the deck.\n", card);
    stack_push(deck, card);

    printf("Taking %d off the top of the deck.\n", stack_pop(deck));
    printf("Taking %d off the top of the deck.\n", stack_pop(deck));
    printf("Taking %d off the top of the deck.\n", stack_pop(deck));
    stack_free(deck);
}