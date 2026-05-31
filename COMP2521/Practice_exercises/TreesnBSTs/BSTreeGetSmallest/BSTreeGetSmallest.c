
#include "BSTree.h"

#include <stdlib.h>

// Your task is to write a function, BSTreeGetSmallest, 
// that returns a pointer to the node containing the 
// smallest value in the given BST. If the tree is empty, 
// return NULL.

BSTree BSTreeGetSmallest(BSTree t) {
	// TODO
	if (t == NULL) {
		return NULL;
	// if there is no left node, means the curr node is the lowest
	} else if (t->left == NULL) {
		return t;
	// traverse further into the left subtree
	} else {
		t = BSTreeGetSmallest(t->left);
	}

	return t;
}

