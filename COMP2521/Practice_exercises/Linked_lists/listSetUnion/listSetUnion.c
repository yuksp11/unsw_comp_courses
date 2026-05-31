
#include "list.h"

static void listPrepend(List l, int val);
static bool inList(List l, int val);

List listSetUnion(List s1, List s2) {
	List s3 = newList();
	Node curr;
	// loop thru the first set and append the nodes with a given 
	// value in s1 into s3 
	for (curr = s1->head; curr != NULL; curr = curr->next) {
		listPrepend(s3, curr->value);
	}
	Node curr2;
	// loop through the second set
	for (curr2 = s2->head; curr2 != NULL; curr2 = curr2->next) {
		// if that value does not already exist in s3, append it 
		if (!inList(s3, curr2->value)) {
			listPrepend(s3, curr2->value);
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

