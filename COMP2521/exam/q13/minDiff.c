
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "BSTree.h"

static void minDiffR(BSTree t, int *minDiff, int *nodes);

// int minDiff(BSTree t, int l) {
//     // TODO
//     return -1;
// }

int minDiff(BSTree t) {
	// TODO
	// tree empty
	if (t == NULL) {
		return 0;
	}
	int minDiff = 0;
	int nodes = 0;
	// using & because storing the value that the
	// pointer is pointing to into the int variable
	maxDiffR(t, &minDiff, &nodes);

	return minDiff;
}

// function to find the number of nodes in a tree and finding
// the max difference on each side of the tree
static void minDiffR(BSTree t, int *minDiff, int *nodes) {
	int diff = 0;

	// Base case
	if (t == NULL) {
		*minDiff = diff;
		*nodes = 0;
		return;
	}
	int leftDiff, leftNode, rightDiff, rightNode;
	// recurse through the right and left subtrees.
	// storing the value of the pointers into the 
	// int variables
	minDiffR(t->left, &leftDiff, &leftNode);
	minDiffR(t->right, &rightDiff, &rightNode);

	// finding the absolute diff
	diff = abs(leftNode - rightNode);
	if (leftDiff < rightDiff) {
		*maxDiff = leftDiff;
	} else {
		*maxDiff = rightDiff;
	}
	// if int diff obtained is the max,
	// which is more than the value that
	// *maxDiff is currently pointing to,
	// update the value that the *maxDiff 
	// pointer is pointing to
	if (diff < *minDiff) {
		*minDiff = diff;
	}
	*nodes = 1 + leftNode + rightNode;
}



