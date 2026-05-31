// Implementation of the Queue ADT using a linked list

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "Queue.h"

typedef struct node *Node;
struct node {
	Item item;
	Node next;
};

struct queue {
	Node head;
	Node tail;
	int  size;
};

/**
 * Creates a new empty queue
 */
Queue QueueNew(void) {
	Queue q = malloc(sizeof(*q));
	if (q == NULL) {
		fprintf(stderr, "couldn't allocate Queue\n");
		exit(EXIT_FAILURE);
	}

	q->head = NULL;
	q->tail = NULL;
	q->size = 0;
	return q;
}

/**
 * Frees all resources associated with the given queue
 */
void QueueFree(Queue q) {
	Node curr = q->head;
	while (curr != NULL) {
		Node temp = curr;
		curr = curr->next;
		free(temp);
	}
	free(q);
}

/**
 * Adds an item to the end of the queue
 */
void QueueEnqueue(Queue q, Item it) {
	// TODO
	// Creating a new node
	Node newNode = malloc(sizeof(*newNode));
	// setting the data inside the new node to be 'it'
	newNode->item = it;
	newNode->next = NULL; // next pointing to NULL
	if (q->head == NULL) { // if the list is empty, 
		q->head = newNode; // the new head will be pointing to the newNode
		// and the head and tail will be pointing to the same thing,
		// which is the newNode
		q->tail = newNode; 
	} else {
		// making the last element in the list the newNode, 
		q->tail->next = newNode; // old tail next points to the newNode
		q->tail = newNode; // making newNode the new tail, which is the last element in the list
	}
	// increment the size
	q->size ++;
}

/**
 * Removes an item from the front of the queue and returns it
 * Assumes that the queue is not empty
 */
Item QueueDequeue(Queue q) {
	// TODO
	// making a new node to store the value of the head which
	// is the node you want to remove
	Node remove_item = q->head;
	// Remember to declare the data type for this which is 'Item'
	// storing the value if the node you want to remove so that we 
	// can return it in the end
	Item node_value = remove_item->item;

	//reassigning the new head
	q->head = q->head->next;
	// freeing the old head which you have stored in a separate variable
	free(remove_item);
	// decrement the size because I am removing nodes
	q->size --;

	return node_value;
}

/**
 * Gets the item at the front of the queue without removing it
 * Assumes that the queue is not empty
 */
Item QueueFront(Queue q) {
	assert(q->size > 0);

	return q->head->item;
}

/**
 * Gets the size of the given queue
 */
int QueueSize(Queue q) {
	return q->size;
}

/**
 * Returns true if the queue is empty, and false otherwise
 */
bool QueueIsEmpty(Queue q) {
	return q->size == 0;
}

/**
 * Prints the items in the queue to the given file with items space-separated
 */
void QueueDump(Queue q, FILE *fp) {
	for (Node curr = q->head; curr != NULL; curr = curr->next) {
		fprintf(fp, "%d ", curr->item);
	}
	fprintf(fp, "\n");
}

/**
 * Prints out information for debugging
 */
void QueueDebugPrint(Queue q) {

}

