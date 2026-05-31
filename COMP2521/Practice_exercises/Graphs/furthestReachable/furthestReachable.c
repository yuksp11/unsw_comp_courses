
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"
#include "Queue.h"

static int *bfs(Graph g, int src);
static int *getDistances(Graph g, int src);

// Your task is to write a function, furthestReachable, 
// that returns the furthest vertex that is reachable from
// a given source vertex. If there are multiple furthest vertices, 
// return the one with the largest vertex number. If the source 
// vertex is not connected to any other vertices, return the source vertex.

int furthestReachable(Graph g, int src) {
	// TODO
	// getting the distances array
	int *dist = getDistances(g, src);
	int nV = GraphNumVertices(g);
	// loop through to find the index with the 
	// greatest distance and return that index
	int furthest = src;
	for (int i = 0; i < nV; i++) {
		// if distance is valid && if
		// distance to particular vertex is greater than or
		// equal to the initialised index=src,
		// set the furthest index to be that index(furthest)
		// constantly update the furthest index when a further
		// vertex has been discovered
		if (dist[i] != -1 && dist[i] >= dist[furthest]) {
			furthest = i;
		}
	}
	free(dist);
	return furthest;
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
