// Delete elements from a Linked List until it's ordered
// By Yuktha Sri Pathi (z5324137)


#include <stdio.h>
#include <stdlib.h>

// Do not edit this struct. You may use it exactly as
// it is but you cannot make changes to it

// A node in a linked list
struct node {
    int data;
    struct node *next;
};

// ADD ANY FUNCTION DECLARATIONS YOU WISH TO USE HERE

// Remove any nodes in a list that are higher 
// than the node directly after them.
// Return the head of the list.
// The returned list must have no disorder in it!
struct node *remove_disorder(struct node *head) {

    int exit = 0;

    // bigger while loop to find the other disordered elements
    while (exit != 1) {
        struct node *prev = NULL;
        // head changes every time
        struct node *remove_node = head;

        // finding the node that needs to be removed
        // first 2 cases returns as it is inputted, no changes made.
        // leave the while loop with the remove_node pointer pointing to the lesser value
        while (remove_node != NULL && remove_node->next != NULL 
               && remove_node->data <= remove_node->next->data) {

            prev = remove_node;
            remove_node = remove_node->next;

        }
        // if a disordered node was found above, remove it
        if (remove_node != NULL && remove_node->next != NULL) {

            // didnt enter the while loop
            // the very first node is already disordered
            // need to be removed
            if (prev == NULL) {
                // remove_node is the first element of the list
                // setting new head to be the next element in the list
                head = remove_node->next;
            } 
            // disordered node found thru while loop
            else {
                // linking the node before the one u have to remove
                // to the one after the one u want to remove
                prev->next = remove_node->next;
            }
            
            free(remove_node);

        } else {
            // there is no node to remove, 
            // list is not disordered.
            // all ordered
            exit = 1;
        }
    }

    return head;
}
/*
one method:
if (head->next == NULL) {
        return head;
}
struct node *ordered = remove_disorder(head->next);
// if the first node is greater than the second node
// return the list only from the second node
if (head->data > ordered->data) {
    return ordered;
}
if (ordered != head->next) {
    head->next = ordered;
}

    return head;
*/

// These helper functions are for the main below and will
// have no effect on your remove_disorder. They do not
// need to be modified.
struct node *make_list(int a, int b, int c);
void printList(struct node *head);

// This is a main function which could be used
// to test your remove_disorder function.
// It will not be marked.
// Only your remove_disorder function will be marked.
//
// It's recommended to change the int values in this
// main to test whether your remove_disorder is working.
int main(void) {
    // test an ordered list
    struct node *ordered = make_list(1, 2, 3);
    ordered = remove_disorder(ordered);
    printList(ordered);
    
    // test removing one element out of order
    ordered = make_list(1, 3, 2);
    ordered = remove_disorder(ordered);
    printList(ordered);
    
    // test a completely disordered list
    ordered = make_list(3, 2, 1);
    ordered = remove_disorder(ordered);
    printList(ordered);

    // test with the first removal causing more disorder
    ordered = make_list(2, 3, 1);
    ordered = remove_disorder(ordered);
    printList(ordered);
        
    return 0;
}

// A simple function to make a linked list with 3 elements
// This function is purely for the main above
// You will be tested with lists that are more and less
// than 3 elements long
struct node *make_list(int a, int b, int c) {
    struct node *head = malloc(sizeof (struct node));
    struct node *n = head;
    n->data = a;
    n->next = malloc(sizeof (struct node));
    n = n->next;
    n->data = b;
    n->next = malloc(sizeof (struct node));
    n = n->next;
    n->data = c;
    n->next = NULL;
    
    return head;
}

void printList(struct node *head) {
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}
// ADD ANY FUNCTION DEFINITIONS YOU WISH TO USE HERE

