
#include "list.h"

static void listPrepend(List l, int val);
static bool inList(List l, int val);

// Your task is to write a function, listSetDifference,
// that takes two lists, l1 and l2, that represent sets
// and returns a new list representing the set difference 
// (l1 - l2). The values in the returned list may be in any 
// order - the testing program will sort the list before
// displaying it. Since the lists l1 and l2 represent sets, 
// you may assume that no value appears more than once in a 
// list. You should not modify the given lists.

List listSetDifference(List l1, List l2) {
	// TODO
	List s3 = newList();
	Node curr; // while looping thru l1
	// looping thru l1 to check for differences in elements
	for (curr = l1->head; curr != NULL; curr = curr->next) {
		// if the element in l1 is not in l2, hence a difference
		if (!inList(l2, curr->value)) {
			listPrepend(s3, curr->value);
		}	
	}
	return s3;
}

// to create a new node to be inserted into the new list
// and assign its position in the list
static void listPrepend(List l, int val) {
	Node n = newNode(val);
	n->next = l->head;
	l->head = n;
}

// to check if a node with a certain value already exists in the list
// if it does, do not append that new node with its same value
// if it does not, append that new node which has a diff value
static bool inList(List l, int val) {
	for (Node curr = l->head; curr != NULL; curr = curr->next) {
		if (curr->value == val) {
			return true;
		}
	}
	return false;
}




