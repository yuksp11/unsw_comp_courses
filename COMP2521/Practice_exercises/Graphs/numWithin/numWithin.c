
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"
#include "Queue.h"

static int *bfs(Graph g, int src);
static int *getDistances(Graph g, int src);

// Your task is to write a function, numWithin, that 
// determines the number of vertices that are within 
// a given distance of the given source vertex.

int numWithin(Graph g, int src, int dist) {
	// TODO
	// getting the distances array
	int *distances = getDistances(g, src);
	int nV = GraphNumVertices(g);

	int counter = 0;
	for (int i = 0; i < nV; i++) {
		// if the distance is valid and <= the required
		// distance to hit, count the number of vertices 
		// satisfy that condition
		if (distances[i] != -1 && distances[i] <= dist) {
			counter++;
		}
	}
	free(distances);

	return counter;
}

// gets the distances of all vertices from src
// stores it in a distances array and returns it
static int *getDistances(Graph g, int src) {
	int *pred = bfs(g, src);
	int nV = GraphNumVertices(g);
	int *distances = malloc(nV * sizeof(int));
	for (int v = 0; v < nV; v++) {
		// vertices not visited
		if (pred[v] == -1) {
			distances[v] = -1;
		// while loop backwards starting from the v vertex and
		// looping to the starting point
		} else {
			int distance = 0;
			int curr = v;
			while (curr != src) {
				// adding the distance on the backtracking path
				distance++;
				// new curr is the one prev to it in the pred array
				curr = pred[curr];
			}
			// appending the distance req to go to that v
			distances[v] =  distance;
		}
	}
	free(pred);
	return distances;
}


// performs a bfs starting at src and returns an array of predecessors
static int *bfs(Graph g, int src) {
	// Using BFS algo to find all the possible paths first
	int nV = GraphNumVertices(g);
	int *pred = malloc(nV * sizeof(int));
	// initialising all the values in the pred array to be -1
	for (int i = 0; i < nV; i++) {
		pred[i] = -1;
	}
	// setting the pred array's starting location
	pred[src] = src;
	Queue q = QueueNew();
	QueueEnqueue(q, src);
	
	// loop while the dest is not found yet
	while (!QueueIsEmpty(q)) {
		int curr;
		curr = QueueDequeue(q);
		int next;
		for (next = 0; next < nV; next++) {
			if(GraphIsAdjacent(g, curr, next) && pred[next] == -1) {
				pred[next] = curr;
				QueueEnqueue(q, next);
				
			}
		}

	}
	QueueFree(q);
	
	return pred;
}
