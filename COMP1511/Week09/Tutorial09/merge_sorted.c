// The function merge_sorted is used to merge two ordered lists. 
// It will combine two sorted list into a new sorted list (non-decreasing).


struct node *merge_sorted_iter(struct node *list1, struct node *list2) {
    struct node *start;
    struct node *n;
    if (list1 == NULL) {
        return list2;
    } else if (list2 == NULL) {
        return list1;
    }
    // checking based on the first elements of both lists,
    // which list's element will be the first in the merged list.
     else if (list1->data < list2->data) {
        start = list1;
        n = list1;
        list1 = list1->next;
    } else {
        start = list2;
        n = list2;
        list2 = list2->next;
    }
    // comparing both lists, starting from the second element.
    // leaves the while loop when:
    // either list 1 or list 2 reaches NULL
    while (list1 != NULL && list2 != NULL) {
        if (list1->data < list2->data) {
            // the next element in the list will be the second element from list 1
            n->next = list1;
            // reassigning the n to be the second element,
            // so for the next loop, can point to its next.
            n = list1;
            list1 = list1->next;
        } else {
            n->next = list2;
            n = list2;
            list2 = list2->next;
        }
    }
    // if list 1 already reached NULL, 
    // assigning the last element of the new list to be the 
    // last element of list 2.
    if (list1 == NULL) {
        n->next = list2;
    } else {
        n->next = list1;
    }
    return start;
}