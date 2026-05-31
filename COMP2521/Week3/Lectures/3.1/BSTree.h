// This file defines the ADT

// struct data type
typedef struct Node *Tree;
// the Tree stores ints
typedef int Item;

Tree TreeCreate(Item it);
void TreeDestroy(Tree t); // takes in a Tree and frees the memory
// takes in a Tree, inserts the item into the tree, 
// returns a pointer to the root of the tree
Tree TreeInsert(Tree t, Item it); 
void TreePrint(Tree t);
