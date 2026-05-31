#include <stdio.h>
#include <stdlib.h>

struct node {
    struct node *next;
    int         data;
};

struct node *create_list(int start, int finish);
int sum_list(struct node *head);
void free_list(struct node *head);

int main(int argc, char *argv[]) {
    // creates a list containing 10 integers 11..20
    struct node *head = create_list(11, 20);
    int sum = sum_list(head);
    printf("%d\n", sum); // prints 155
    free_list(head);

    return 0;
}

// return sum of data fields of list
int sum_list(struct node *head) {
    if (head == NULL) {
        return 0;
    } else {
        return head->data + sum_list(head->next);
    }
}

// free all the node in a list
void free_list(struct node *head) {
    if (head != NULL) {
        free_list(head->next);
        free(head);
    }
}

// create a list of the integers start..finish
// return pointer to head
struct node *create_list(int start, int finish) {
    if (start > finish) {
        return NULL;
    } else {
        struct node *new_node = malloc(sizeof (struct node));
        new_node->data = start;
        new_node->next = create_list(start + 1, finish);
        return new_node;
    }
}