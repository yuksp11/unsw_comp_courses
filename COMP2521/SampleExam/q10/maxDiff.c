
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "BSTree.h"

static void maxDiffR(BSTree t, int *maxDiff, int *nodes);

// The function takes one argument: a binary search tree, 
// and returns the maximum absolute node difference. 
// We define the absolute node difference of a tree node as 
// the absolute difference between the number of nodes in its 
// left subtree and the number of nodes in its right subtree.
// The maximum absolute node difference of a tree is therefore 
// the largest absolute node difference over all the nodes in 
// the tree. The maximum absolute node difference of an empty 
// tree is defined to be 0.

int maxDiff(BSTree t) {
	// TODO
	// tree empty
	if (t == NULL) {
		return 0;
	}
	int maxDiff = 0;
	int nodes = 0;
	// using & because storing the value that the
	// pointer is pointing to into the int variable
	maxDiffR(t, &maxDiff, &nodes);

	return maxDiff;
}

// function to find the number of nodes in a tree and finding
// the max difference on each side of the tree
static void maxDiffR(BSTree t, int *maxDiff, int *nodes) {
	int diff = 0;

	// Base case
	if (t == NULL) {
		*maxDiff = diff;
		*nodes = 0;
		return;
	}
	int leftDiff, leftNode, rightDiff, rightNode;
	// recurse through the right and left subtrees.
	// storing the value of the pointers into the 
	// int variables
	maxDiffR(t->left, &leftDiff, &leftNode);
	maxDiffR(t->right, &rightDiff, &rightNode);

	// finding the absolute diff
	diff = abs(leftNode - rightNode);
	if (leftDiff > rightDiff) {
		*maxDiff = leftDiff;
	} else {
		*maxDiff = rightDiff;
	}
	// if int diff obtained is the max,
	// which is more than the value that
	// *maxDiff is currently pointing to,
	// update the value that the *maxDiff 
	// pointer is pointing to
	if (diff > *maxDiff) {
		*maxDiff = diff;
	}
	*nodes = 1 + leftNode + rightNode;
}

