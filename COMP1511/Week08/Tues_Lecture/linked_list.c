#include <stdio.h>
#include <stdlib.h>

struct node {
    struct node *next;
    int data;
};

struct node *create_node(int d, struct node *n);
void print_list(struct node *n);


int main(void) {
    // putting things to the front of the list, adding on
    struct node *head = create_node(5, NULL);
    head = create_node(4, head);
    head = create_node(3, head);
    print_list(head);

    return 0;
}

// this is the code to print any size list
void print_list(struct node *list_head) {
    struct node *p = list_head;
    // when p is NULL, the loop stops
    // all items before p printed
    while (p != NULL) {
        // when enters loop, p is not NULL
        // ensuring that we are not using a NULL pointer
        // executes under each list element
        printf("%d\n", p -> data);
        // all list items printed
        p = p -> next;
    } 


}

/*
// always give me a list of 3+ nodes
// to print a fixed size list
void print_list(struct node *n) {
    printf("%d\n", n -> data);
    printf("%d\n", n -> next-> data);
    printf("%d\n", n -> next-> next -> data);
}
*/

struct node *create_node(int d, struct node *n) {
    // sizeof is how many bytes does a struct node need
    struct node *new_node = malloc(sizeof (struct node));
    new_node -> next = n;
    new_node -> data = d;

    return new_node;
}