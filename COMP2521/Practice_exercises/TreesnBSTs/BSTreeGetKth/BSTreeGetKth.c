
#include <stdlib.h>

#include "BSTree.h"

static int BSTreeSize(BSTree t);

// Your task is to write a function, BSTreeGetKth, that 
// returns the k'th smallest value in the given BST. You 
// can assume that k is between 0 and N - 1, where N is the 
// size of the tree.

int BSTreeGetKth(BSTree t, int k) {
	// TODO
	// number of nodes in the left subtree
	int leftSize = BSTreeSize(t->left);
	// if the k index is = to the size of the left subtree
	// means the initial root node is the kth value
	if (k == leftSize) {
		return t->value;
	// if k value is smaller than leftSize,
	// the kth node has to be in the left subtree
	} else if (k < leftSize) {
		// so traverse thru the left subtree to find the kth node
		return BSTreeGetKth(t->left, k);
	} else {
		return BSTreeGetKth(t->right, k - leftSize - 1);
	}
}

// function to find the number of nodes in a tree
static int BSTreeSize(BSTree t) {
	if (t == NULL) {
		return 0;
	} else {
		return 1 + BSTreeSize(t->left) + BSTreeSize(t->right);
	}
}