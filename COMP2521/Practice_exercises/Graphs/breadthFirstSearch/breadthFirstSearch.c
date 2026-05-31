
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"
#include "Queue.h"

// Your task is to write a function, breadthFirstSearch, 
// that performs a breadth first search on a graph starting 
// at the given vertex. It should print out the vertices as 
// they are visited. If a vertex has multiple neighbours, visit 
// the neighbour with the smallest vertex number first.

void breadthFirstSearch(Graph g, int src) {
	// TODO
	// initialising the visited array to all zeros
	// purpose of this array is so that no vertices get visited twice
	int *visited = calloc(GraphNumVertices(g), sizeof(int));
	printf("%d ", src); // starting at the src vertex value
	visited[src] = 1; // setting the starting vertex of value src to be visited
	Queue Q = QueueNew();
	QueueEnqueue(Q, src);
	int v;
	while (!QueueIsEmpty(Q)) {
		v = QueueDequeue(Q);
		for (int w = 0; w < GraphNumVertices(g); w++) {
			// if that vertice w is adj to vertice v to start off && not visited yet
			if (GraphIsAdjacent(g, v, w) && !visited[w]) {
				printf("%d ", w);
				visited[w] = 1;
				QueueEnqueue(Q, w);
			}
		}
	}
	free(visited);
	QueueFree(Q);
}

// static void findBFS(Graph g, )
