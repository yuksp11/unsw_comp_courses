// Linked Lists Hurdle 2
// By Yuktha Sri Pathi (z5324137)

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct node {
    struct node *next;
    int          data;
};

struct node *delete_last(struct node *head);
struct node *strings_to_list(int len, char *strings[]);
void print_list(struct node *head);

// DO NOT CHANGE THIS MAIN FUNCTION

int main(int argc, char *argv[]) {
    // create linked list from command line arguments
    struct node *head = strings_to_list(argc - 1, &argv[1]);

    struct node *new_head = delete_last(head);
    print_list(new_head);

    return 0;
}


//
// Delete the last node in list.
// The deleted node is freed.
// The head of the list is returned.
//
struct node *delete_last(struct node *head) {

    if (head == NULL) {
        return NULL;
    }
    else if (head->next == NULL) {

        free(head);
        return NULL;
    }
    else {
        struct node *second_last_node = head;
        // leave the while loop with the curr 
        // pointer pointing to the second last node
        while (second_last_node->next->next != NULL) {
            second_last_node = second_last_node->next;
        }
        // free-ing the last node
        free(second_last_node->next);
        // setting the next pointer of the 
        // second_last_node to point to NULL
        // meaning that the second last node
        // is now the new last node
        second_last_node->next = NULL;

        return head;

    }

}


// DO NOT CHANGE THIS FUNCTION
// create linked list from array of strings
struct node *strings_to_list(int len, char *strings[]) {
    struct node *head = NULL;
    for (int i = len - 1; i >= 0; i = i - 1) {
        struct node *n = malloc(sizeof (struct node));
        assert(n != NULL);
        n->next = head;
        n->data = atoi(strings[i]);
        head = n;
    }
    return head;
}

// DO NOT CHANGE THIS FUNCTION
// print linked list
void print_list(struct node *head) {
    printf("[");

    for (struct node *n = head; n != NULL; n = n->next) {
        // If you're getting an error here,
        // you have returned an invalid list
        printf("%d", n->data);
        if (n->next != NULL) {
            printf(", ");
        }
    }
    printf("]\n");
}

