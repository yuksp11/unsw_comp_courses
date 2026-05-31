
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "Queue.h"

#define LARGE_NUM 20000

int main(void) {
	Queue q = QueueNew();

	// TODO
	// Write a benchmark test to demonstrate the difference in
	// efficiency between ArrayQueue and CircularArrayQueue
	// enqueue LARGE_NUM of numbers
	for (int i = 1; i <= LARGE_NUM; i++) {
		QueueEnqueue(q, i);
	}

	// dequeue the numbers
	for (int j = 1; j <= LARGE_NUM; j++) {
		QueueDequeue(q);
	}

	QueueFree(q);

}

