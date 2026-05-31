
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"

bool GraphIsAdjacent(Graph g, Vertex v, Vertex w);
static bool validV(Graph g, Vertex v);
static int diff(Graph g, Vertex src, Vertex v, int *visited);

int maxDegreeDiff(Graph g) {
    // TODO
    int *visited = malloc(GraphNumVertices(g) * sizeof(int));
    int absDiff = 0;;
    for (Vertex v = 0; v < GraphNumVertices(g); v++) {
        // initialising visited array to -1 which is not visited
        for (int i = 0; i < GraphNumVertices(g); i++) {
            visited[i] = -1;
        }
        // checking if the same node creates a cycle back to itself
        if (absDiff < diff(g, v, v, visited)) {
            absDiff = diff(g, v, v, visited);
        }
    } 
    free(visited); // freeing the visited array
    return absDiff;
}


static int diff(Graph g, Vertex src, Vertex v, int *visited) {
	int nV = GraphNumVertices(g);
	visited[v] = 1; // setting the first vertex to be visited
    int absDiff = 0;
    int outCounter = 0;
    int inCounter = 0;
	for (int w = 0; w < nV; w++) {
		// if the 2 vertices are adjacent
		if (GraphIsAdjacent(g, v, w)) {
            outCounter++;
        }
        if (GraphIsAdjacent(g, w, v)) {
            inCounter++;
        }
        if (visited[w] == -1) {
            diff(g, src, w, visited);
        }
    }

    absDiff = abs(outCounter - inCounter);
    return absDiff;
}

// Checks if a vertex is valid in a graph
static bool validV(Graph g, Vertex v) {
    return (v >= 0 && v < g->nV);
}

// Returns true if there is an edge from 's' to 'd', false otherwise
bool GraphIsAdjacent(Graph g, Vertex v, Vertex w) {
    assert(validV(g, v) && validV(g, w));

    if (g->edges->next->value == ve)
}