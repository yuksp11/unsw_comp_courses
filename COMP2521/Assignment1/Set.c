// Implementation of the Set ADT using a balanced BST
// COMP2521 22T2 Assignment 1

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Set.h"
#include "SetStructs.h"

typedef struct node *Tree;
typedef int Item;
typedef struct cursor *SetCursor;

// Helper Functions Headers
static Tree NewNode(Item it);
static void FreeTree(Tree t);
static void ShowInOrderTree(Tree t);
static int NumNodesTree(Tree t);
static bool SearchTree(Tree t, Item it);
static Tree rotateRight(Tree n1);
static Tree rotateLeft(Tree n1);
static Tree InsertAVLTree(Tree t, Item it);
static int HeightTree(Tree t);
static void MergeTree(Tree t, Set s);
static void IntersectTree(Tree t1, Tree t2, Set s);
static void DifferenceTrees(Tree t1, Tree t2, Set s);
static int MinValueNode(Tree t);
static int FloorTree(Tree t, Item it);
static int CeilingTree(Tree t, Item it);
// static void InOrderCursor(Set s, SetCursor cur);



////////////////////////////////////////////////////////////////////////
// Basic Operations

/**
 * Creates a new empty set
 */
Set SetNew(void) {
	Set new = malloc(sizeof(struct set));
	new->tree = NULL;
	
	return new;
}

/**
 * Frees all memory associated with the given set
 */
void SetFree(Set s) {
	if (s != NULL) {
		FreeTree(s->tree);
		free(s);
	}
	return;
}

/**
 * Inserts an item into the set
 */
void SetInsert(Set s, int item) {
	// if the set is empty
	if (s == NULL) {
		return;
	}
	 
	s->tree = InsertAVLTree(s->tree, item);
}

/**
 * Returns the number of elements in the set
 */
int SetSize(Set s) {
	
	if (s == NULL) {
		return 0;
	}
	
	return NumNodesTree(s->tree);
}

/**
 * Returns true if the set contains the given item, and false otherwise
 */
bool SetContains(Set s, int item) {

	if (s == NULL) {
		return false;
	} else {
		return SearchTree(s->tree, item);
	}
	
}

/**
 * Prints the given set in the format
 * {elem1, elem2, elem3}
 */
void SetShow(Set s) {

	if (s == NULL) {
		return;
	} else {
		printf("{");
		ShowInOrderTree(s->tree);
		printf("}");
		return;
	}
	
}

////////////////////////////////////////////////////////////////////////
// Further Operations

/**
 * Returns a new set representing the union of the two sets
 */
Set SetUnion(Set s1, Set s2) {
	
	Set new = SetNew();
	// appends both seperate sets into a new set
	// duplicates are handled by the tree as the tree
	// does not support duplicates
	MergeTree(s1->tree, new);
	MergeTree(s2->tree, new);

	return new;

}

/**
 * Returns a new set representing the intersection of the two sets
 */
Set SetIntersection(Set s1, Set s2) {
	
	Set new = SetNew();
	IntersectTree(s1->tree, s2->tree, new);

	return new;
}

/**
 * Returns a new set representing the set difference s1 - s2
 */
// elements that are in s1 but not s2
Set SetDifference(Set s1, Set s2) {
	
	Set new = SetNew();
	DifferenceTrees(s1->tree, s2->tree, new);

	return new;
}

/**
 * Returns true if the two sets are equal, and false otherwise
 */
bool SetEquals(Set s1, Set s2) {
	// if there is no difference between the 2 sets,
	// means the sets are equal
	Set compare = SetDifference(s1, s2);
	if (SetSize(compare) == 0) {
		SetFree(compare); 
		return true;
	}
	SetFree(compare); 
	return false;
}

/**
 * Returns true if set s1 is a subset of set s2, and false otherwise
 */
bool SetSubset(Set s1, Set s2) {

	Set compare = SetIntersection(s1,s2);
	// if s1 contains more elements than s2, 
	// it cannot be a subset of s2
	if ((SetSize(s1) > SetSize(s2))) {
		return false;
	} 
	// if the number of common elements elements of the two sets
	// are the same as that of the smallest set (s1)
	else if (SetSize(compare) == SetSize(s1)) {
		SetFree(compare);
		return true;
	}
	SetFree(compare);
	return false;
}

/**
 * Finds the floor of a given item in a set
 */
int SetFloor(Set s, int item) {
	return FloorTree(s->tree, item);
}

/** 
 * Returns the ceiling of a given item in a set
 */
int SetCeiling(Set s, int item) {
	return CeilingTree(s->tree, item);
}

////////////////////////////////////////////////////////////////////////
// Cursor Operations

/**
 * Creates a new cursor positioned at the smallest element of the set
 */
SetCursor SetCursorNew(Set s) {
	printf("entering SetCursorNew function\n");
	SetCursor NewCursor = malloc(sizeof(struct cursor));
	NewCursor->item = MinValueNode(s->tree);
	printf("value of the first node which is the smallest: %d\n", NewCursor->item);

	return NewCursor;
}

/**
 * Frees all memory associated with the given cursor
 */
void SetCursorFree(SetCursor cur) {
	if (cur != NULL) {
		SetFree(cur->set);
		free(cur);
	}
	return;
}

/**
 * Returns the element at the cursor's current position, and then moves
 * the cursor to the next greatest element. If there is no next greatest
 * element, then all subsequent calls to SetCursorNext on this cursor
 * should return UNDEFINED.
 */
int SetCursorNext(SetCursor cur) {

	if (cur != NULL) {
		return (cur->item);
	} 

	return UNDEFINED;
}

////////////////////////////////////////////////////////////////////////
// Helper Functions


// make a new node containing an item
// code source from Lecture 3 
static Tree NewNode(Item it) {
	Tree new = malloc(sizeof(struct node));
	assert(new != NULL);
	new->item = it;
	new->left = NULL;
	new->right = NULL;
	return new;
}


// free memory associated with Tree
// traverses through the entire tree to free the nodes
// code source from Lecture 3 
static void FreeTree(Tree t) {
	if (t != NULL) {
		FreeTree(t->left);
		FreeTree(t->right);
		free(t);
	}
}


// displays the elements in the tree in ascending order.
// adds commas in between numbers
// code source from Lecture 3 
static void ShowInOrderTree(Tree t) {
	if (t != NULL) {
		ShowInOrderTree(t->left);
		// if the one left of left is not empty,
		// add a comma as there is going to be a number 
		// following it
		if (t->left != NULL) {
			printf(", ");
		}
		printf("%d", t->item);
		if (t->right != NULL) {
			printf(", ");	
		}	
		ShowInOrderTree(t->right);
	} 
}


// insert a new item in a AVL tree which has the time complexity of O(logn)
// pseudocode source from Lecture 4.2
static Tree InsertAVLTree(Tree t, Item it) {
	if (t == NULL) {
		return NewNode(it);
	} else if (it == t->item) {
		return t;
	} 
	if (it < t->item) {
		t->left = InsertAVLTree(t->left, it);
	} else if (it > t->item) {
		t->right = InsertAVLTree(t->right, it);
	}
	int LHeight = HeightTree(t->left);
	int RHeight = HeightTree(t->right);
	if ((LHeight - RHeight) > 1) {
		if (it > t->left->item) {
			t->left = rotateLeft(t->left);
		}
		t = rotateRight(t);
	} else if ((RHeight - LHeight) > 1) {
		if (it > t->right->item) {
			t->right = rotateRight(t->right);
		}
		t = rotateLeft(t);
	}
	return t;
	
}


// counts number of nodes in a tree
// code source from Lecture 3 
static int NumNodesTree(Tree t) {
	if (t == NULL) {
		return 0;
	} else {
		return 1 + NumNodesTree(t->left) + NumNodesTree(t->right);
	}	
}

// false if cannot find the item and true if found
// code source from Lecture 3 
static bool SearchTree(Tree t, Item it) {
	if (t == NULL) {
		return false;	
	}
	else if (it < t->item) {
		return SearchTree(t->left, it);
	}	
	else if (it > t->item) {
		return SearchTree(t->right, it);
	}	
	else {
		return true;
	}
		
}

// used in balancing a tree, rotate the tree right
// left node comes up to become the new root
// code source from Lecture 3 
static Tree rotateRight(Tree n1) {
	Tree n2 = n1->left;
	if (n1 == NULL || n2 == NULL) {
		return n1;
	}
	n1->left = n2->right;
	n2->right = n1;
	return n2;
}

// used in balancing a tree, rotate the tree left
// right node comes up to become the new root
// code source from Lecture 3 
static Tree rotateLeft(Tree n1) {
	Tree n2 = n1->right;
	if (n1 == NULL || n2 == NULL) {
		return n1;
	}
	n1->right = n2->left;
	n2->left = n1;
	return n2;
}

// computes the height of the tree
// code logic from Tutorial 4
static int HeightTree(Tree t) { 
	if (t == NULL) { // when tree is empty
		return -1; // height is -1 so that for a tree with only one node, height 1
	} 
	// efficient to save the recursion in a variable
	// so dont have to keep traversing thru the tree, more efficient
	int lh = HeightTree(t->left);
	int rh = HeightTree(t->right);
	
	// is lh > rh?
	// if so, return the lh,
	// if not, return the rh
	return 1 + (lh > rh ? lh : rh);
}

// union of a tree into a new set
static void MergeTree(Tree t, Set s) {
	
	if (t == NULL) {
		return;
	}
	// traverse through the tree and insert them 
	// in the inorder way
	MergeTree(t->left, s);
	SetInsert(s, t->item);
	MergeTree(t->right, s);	
}

// final set s should contain all the common elements in both trees
static void IntersectTree(Tree t1, Tree t2, Set s) {

	if (t1 == NULL || t2 == NULL) {
		return;
	}
	// inorder traversal to the left of t1
	IntersectTree(t1->left, t2, s);
	// if the item in t1 is there in t2, return true
	if (SearchTree(t2, t1->item) == true) {
		// since it is there, add it into s because we need it
		SetInsert(s, t1->item);
	}
	// traverse to the right of t1
	IntersectTree(t1->right, t2, s);

}

// t1-t2, so the final set should contain the elements
// in t1 that is not there in t2
static void DifferenceTrees(Tree t1, Tree t2, Set s) {
	if (t1 == NULL || t2 == NULL) {
		return;
	}

	// inorder traversal to the left of t1
	DifferenceTrees(t1->left, t2, s);
	// if the item in t1 is not there in t2, return false
	if (SearchTree(t2, t1->item) == false) {
		// since it is not there, add it into s because we need it
		SetInsert(s, t1->item);
	}
	// traverse to the right of t1
	DifferenceTrees(t1->right, t2, s);
	
}


// finding the node with the minimum value in the tree
static int MinValueNode(Tree t) {

	Tree current = t;
	
	// loop down to find the leftmost leaf 
	while (current->left != NULL) {
		current = current->left;
	}
	return(current->item);

}

// to find the floor in a tree
// node in the tree should be the largest node in the tree
// that is less than or equal to 'it'
static int FloorTree(Tree t, Item it) {
	// Base case

	// when the node is empty
	if (t == NULL) {
		return UNDEFINED;
	}
	
	// when the item in the node is equal to 'it',
	// that is the floor, can stop traversing and return the node
	if (t->item == it) {
		return t->item;
	}

	// If node's item is larger than 'it', floor must be in left subtree
	// as we are looking for a value that is lesser than the 'it' value
	if (t->item > it) {
		return FloorTree(t->left, it);
	}
	
	// Else, either right subtree or root node has the floor value
	else {
		int floor = FloorTree(t->right, it);
		// exception for UNDEFINED because it is being returned in base case
		// is:
		// 1. floor value less than or equal to 'it' AND
		// 2. floor value not UNDEFINED ??
		// if so, return the floor value as it is the one we are looking for
		// if not, return the item inside the node
		return (floor<=it && floor!=UNDEFINED)? floor : t->item; 
	}

}


// to find the ceiling in a tree
// node in the tree should be the smallest node in the tree
// that is more than or equal to 'it'
static int CeilingTree(Tree t, Item it) {
	// Base case 
	if (t == NULL) {
		return UNDEFINED;
	}

	// when the item in the node is equal to 'it',
	// that is the ceiling, can stop traversing and return the node 
	if (t->item == it) {
		return t->item;
	}
	// If node's item is smaller than 'it', ceiling must be in left subtree
	// as we are looking for a value that is larger than the 'it' value
	if (t->item < it) {
		return CeilingTree(t->right, it);
	}
	// Else, either left subtree or root node has the ceiling value 
	int ceiling = CeilingTree(t->left, it); 
	// is ceiling more than ot equal to item?
	// if so, return ceiling value stored
	// if not, return
	return (ceiling >= it) ? ceiling : t->item; 
}

/*
static void InOrderCursor(SetCursor cur) {
	if (s != NULL) {
		InOrderCursor(cur->left);
		InsertCursor(cur, cur->item)
		InOrderCursor(cur->right);
	} 
}

static void InsertCursor(SetCursor cur, int item) {
	// if the set is empty
	if (cur == NULL) {
		return;
	}
	 
	cur->set = SetInsert(cur->set, item);
}


// Putting this set s into a curr that I will traverse thru
static void InOrderCursor(Set s, SetCursor cur) {
	printf("entering InOrderCursor\n");
	if (s != NULL) {
		MergeTree(s->tree, cur->set);
	}
}
*/