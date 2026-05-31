// A list of 10 items is created with create_list summed with sum_list and then freed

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
    struct node *n = head;
    int total = 0;
    while (n != NULL) {
        total += n->data;
        n = n->next;
    }
    return total;
}

// writing sum_list recursively
int sum_list(struct node *head) {
    if (head == NULL) {
        return 0;
    } else {
        return head->data + sum_list(head->next);
    }
}


// free all the node in a list
void free_list(struct node *head) {
    struct node *p = head;
    while (p != NULL) {
        struct node *next_node = p->next;
        free(p);
        p = next_node;
    }
}

// writing free_list recursively
void free_list(struct node *head) {
    if (head != NULL) {
        free_list(head->next);
        free(head);
    }
    free(head);
    free_list(head->next);
}

// create a list of the integers start..finish
// return pointer to head
struct node *create_list(int start, int finish) {
    struct node *head = NULL;
    // create list starting from last node
    int i = finish;
    while (i >= start) {
        struct node *new_node = malloc(sizeof (struct node));
        new_node->data = i;
        new_node->next = head;
        head = new_node;
        i--;
    }
    return head;
}

// writing create_list recursively
struct node *create_list(int start, int finish) {

    if (start > finish) {
        return NULL;
    } else {
        struct node *head = malloc(sizeof (struct node));
        head->data = start;
        head->next = create_list(start + 1, finish);

        return head;
        
    }
}
    
