// looping backwards

struct node {
    // add new prev pointer
    struct node *prev;
}

// moditfy create node func:
new_node->prev = NULL;

// in the main function:

struct node *curr = tail;
while (curr != NULL) [
    curr = curr->prev;

]

// loop back without prev pointers
// call on 1
//  call on 2
//   call on 3

void print_backwards(struct node *head) {
    // do all the calls first
    printf("new call of print_backwards: head == ");
    // base case
    // when we wanna stop
    if (head == NULL) {
        printf("X\n");
        return;
    }
    printf("%d\n", head->data);
    // do something before
    // recursive
    print_backwards(head->next);
    // printing the last thing first.
    // doesn't come to this printf statement to print backwards,
    // until it finishes the above recursive statement for 
    // the list in order.
    printf("%d->", head->data);
    // do something after

}

// free list

void free_list(struct node *head) {
    struct node *curr = head;
    // because there is nothing before the head
    struct node *prev = NULL;
    while (curr != NULL) {
        prev = curr;
        curr = curr->next;
        free(prev);
    }

}