// Print out the elements of a Linked List
// By Yuktha Sri Pathi (z5324137)

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct node {
    struct node *next;
    int          data;
};

void print(struct node *head);
struct node *strings_to_list(int len, char *strings[]);

// DO NOT CHANGE THIS MAIN FUNCTION

int main(int argc, char *argv[]) {
    // create linked list from command line arguments
    struct node *head = strings_to_list(argc - 1, &argv[1]);

    print(head);

    return 0;
}


// print a linked list in this format:
// 17 -> 34 -> 51 -> 68 -> X
void print(struct node *head) {
    // curr is pointing to the head
    // storing the head linked link into a new temporary 
    // linked list called curr
    struct node *curr = head;
    while (curr != NULL) {
        // printing the data which the current node is pointing at
        printf("%d -> ", curr->data);
        // setting the new current to be the next in line
        curr = curr->next;
    }
    printf("X\n");
    
}


// DO NOT CHANGE THIS FUNCTION

// create linked list from array of strings
struct node *strings_to_list(int len, char *strings[]) {
    struct node *head = NULL;
    // (start, end, incrementing/decrementing)
    for (int i = len - 1; i >= 0; i = i - 1) {
        struct node *n = malloc(sizeof (struct node));
        // checking if memory allocated of not
        assert(n != NULL);
        n->next = head;
        n->data = atoi(strings[i]);
        head = n;
    }
    return head;
}