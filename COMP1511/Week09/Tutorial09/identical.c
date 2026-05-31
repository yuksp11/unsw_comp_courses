
int identical(struct node *first_list, struct node *second_list) {

    struct node *first_curr = first_list;
    struct node *second_curr = second_list;

    while (first_curr != NULL && second_curr != NULL) {

        if (first_curr->data != second_curr->data) {
            return NOT_IDENTICAL;
        }

        first_curr = first_curr->next;
        second_curr = second_curr->next;

    }
    // but what if:
    // first list: 1->2->3->NULL
    // second list: 1->2->3->4->5->6->NULL
    // they leave the first while loop because the first list reaches NULL
    // however the two lists lengths dont match and the rest of the elements dont
    // Hence, if the 2 strings to exactly match, they should both leave
    // the while loop with their curr pointers pointing to NULL.
    // using || because if either one of them doesn't point to NULL,
    // they dont match.
    // cannot use && because there will definitely be one of them
    // pointing to NULL, thats why they left the while loop.
    if (first_curr != NULL || second_curr != NULL) {
        return NOT_IDENTICAL;
    }

    return IDENTICAL;
}