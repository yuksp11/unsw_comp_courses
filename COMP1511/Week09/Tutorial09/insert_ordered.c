// The function insert_ordered is used to construct ordered lists.
// It will insert the supplied value at the appropriate point 
// in the list remains sorted (non-decreasing).
// INCREASING LIST

struct node *insert_ordered(int item, struct node *list) {
    struct node *n;
    struct node *new = malloc(sizeof *new);
    if (new == NULL) {
        fprintf(stderr, "Out of memory");
        exit(1);
    }
    // storing the value of item into the new node we want to add.
    new->data = item;
    // when list == NULL, since it has no elements,
    // add the new element to the head of the linked list.
    // when item < list->data happens, it means we want to 
    // add the new node to the head of the linked list.
    if (list == NULL || item < list->data) {
        new->next = list;
        return new;
    }
    n = list;
    // leaves the while loop when;
    // either the next in line is NULL,
    // or when the next in line is more than the value of item.
    while (n->next != NULL && n->next->data < item) {
        n = n->next;
    }
    // making new's next to point to the one which is JUST larger 
    // than it which is n->next.
    new->next = n->next;
    n->next = new;
    return list;
}