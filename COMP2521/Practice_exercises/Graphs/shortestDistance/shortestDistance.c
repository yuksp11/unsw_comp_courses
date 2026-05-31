
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"
#include "Queue.h"

// Your task is to write a function, shortestDistance, 
// that returns the number of edges on the shortest path
// between two vertices in the given graph. If there is 
// no path between the two vertices, return -1.
// In this case since the edge weight is 1, number of edges =
// distance of the shortest path between the 2 vertices

int shortestDistance(Graph g, int src, int dest) {
	// TODO
	// Using BFS algo to find all the possible paths first
	int nV = GraphNumVertices(g);
	int pred[nV];
	// initialising all the values in the pred array to be -1
	for (int i = 0; i < nV; i++) {
		pred[i] = -1;
	}
	// setting the pred array's starting location
	pred[src] = src;
	bool found = false; // destination found bool
	Queue q = QueueNew();
	QueueEnqueue(q, src);
	// loop while the dest is not found yet
	while (!found && !QueueIsEmpty(q)) {
		Vertex curr;
		curr = QueueDequeue(q);
		Vertex next;
		for (next = 0; next < nV; next++) {
			if(GraphIsAdjacent(g, curr, next) && pred[next] == -1) {
				pred[next] = curr;
				if (next == dest) {
					found = true;
				} else {
					QueueEnqueue(q, next);
				}
			}
		}

	}
	QueueFree(q);

	// Calculate the distance using the pred array
 	// if the pred[dest] does not contain a value,
	// meaning there was no path that reached it, refers to there
	// being no path between those 2 vertices, hence returning -1
	if (pred[dest] == -1) {
		return -1;
	}
	int distance = 0;
	Vertex curr = dest;
	// while loop backwards starting from the dest and looping
	// to the starting point
	while (curr != src) {
		// adding the distance on the backtracking path
		distance++;
		// new curr is the one prev to it in the pred array
		curr = pred[curr];
	}
	return distance;
}

