// Example Exam Q4:
// Split a list into two
// By Yuktha Sri Pathi (z5324137)


#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct node {
    struct node *next;
    int          data;
};

struct split_list {
    struct node *before;
    struct node *after;
};

struct split_list *split(struct node *head);
struct node *strings_to_list(int len, char *strings[]);
void print_list(struct node *head);

// DO NOT CHANGE THIS MAIN FUNCTION

int main(int argc, char *argv[]) {
    // create linked list from command line arguments
    struct node *head = strings_to_list(argc - 1, &argv[1]);

    struct split_list *list_split = split(head);
    printf("before = ");
    print_list(list_split->before);
    printf("after = ");
    print_list(list_split->after);

    return 0;
}


// Given a list with at least one node, and exactly one 0,
// split the list into a list with everything before the 0,
// and a list with the 0 and everything after.
// Return a malloced split_list struct with each of these lists.
struct split_list *split(struct node *head) {

    struct node *curr = head;
    int zero_counter = 0;

    while (curr != NULL) {

        if (curr->data == 0) {
            break;
        }
        curr = curr->next;
        zero_counter++;
    }

    struct node *counter = head;
    int length_of_list = 0;

    while (counter->next != NULL) {
        length_of_list++;
        counter = counter->next;
    }
    struct split_list *list_to_return = malloc(sizeof (struct split_list));
    int list_counter = 0;
    struct node *current = head;
    struct node *after_counter = head;
 

    // Zero is the first node,
    //  it should return a split_list struct with before = NULL.
    if (zero_counter == 0) {
        list_to_return->before = NULL;
        list_to_return->after = head;

        return list_to_return;       
    }
    // Zero is the last node
    // it should return a split_list struct with 
    // after being a pointer to that zero.
    else if (zero_counter == length_of_list) {
        // to get the pointer to point to the zero
        // which is at the last node
        while (list_counter < length_of_list) {

            current = current->next;
            list_counter++;

        }
        list_to_return->after = current;

        struct node *second_last_node = head;
        // leave the while loop with the
        // pointer pointing to the second last node
        while (second_last_node->next->next != NULL) {
            second_last_node = second_last_node->next;
        }
        // setting the next pointer of the 
        // second_last_node to point to NULL
        // meaning that the second last node
        // is now the new last node
        second_last_node->next = NULL;
        
        list_to_return->before = head;


        return list_to_return;
    }
    // when zero is anywhere in the list
    else {

        // after_counter leaves the while loop
        // pointing at the zero node
        
        while (after_counter->next != NULL) {

            // once we find the node before the zero node
            if (after_counter->next->data == 0) {
                
                // make the after pointer point  
                // to the zero node
                list_to_return->after = after_counter->next;
                // setting the next of the node before the zero 
                // node to point to NULL.
                // this will result in the before pointer
                // pointing to the head of the new linked list
                // which cuts off before the zero.
                after_counter->next = NULL;
                // return list_to_return;
                break;

            }
            after_counter = after_counter->next;

        }
        list_to_return->before = head;

        // making the new head point to the node starting from 0
        // new_head = after_counter->next;
        // list_to_return->after = new_head;    
        return list_to_return;    
    }

    return NULL;     
}


struct split_list *split(struct node *head) {
    struct split_list *list_split = malloc(sizeof(struct split_list));
    list_split->before = NULL;
    list_split->after = NULL;
    // when the zero is the first element
    if (head->data == 0) {
        // zero will be in the 'after' linked list
        list_split->after = head;
        return list_split;
    } 
    // zero at the end and zero anywhere (middle not the first)
    else {
        list_split->before = head;
        struct node *curr = head;

        while (curr->next != NULL) {
            // when u find that the next element is a 0
            if (curr->next->data == 0) {
                list_split->after = curr->next;
                // changes the before
                curr->next = NULL;
                return list_split;
            }
            curr = curr->next;
        }
    }

    return NULL;

}



// DO NOT CHANGE THIS FUNCTION
// create linked list from array of strings
struct node *strings_to_list(int len, char *strings[]) {
    struct node *head = NULL;
    int i = len - 1;
    while (i >= 0) {
        struct node *n = malloc(sizeof (struct node));
        assert(n != NULL);
        n->next = head;
        n->data = atoi(strings[i]);
        head = n;
        i -= 1;
    }   
    return head;
}

// DO NOT CHANGE THIS FUNCTION
// print linked list
void print_list(struct node *head) {
    printf("[");    
    struct node *n = head;
    while (n != NULL) {
        // If you're getting an error here,
        // you have returned an invalid list
        printf("%d", n->data);
        if (n->next != NULL) {
            printf(", ");
        }
        n = n->next;
    }
    printf("]\n");
}