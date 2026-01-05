#ifndef GRAPH_H
#define GRAPH_H

#include <stddef.h>



typedef struct
{
    int to;
    int weight;
} Edge;

typedef struct
{
    Edge *data;
    size_t size;
    size_t capacity;
} EdgeList;

typedef struct
{
    size_t vertex_count;
    int directed; /* non-zero means directed */
    EdgeList *adj; /* array of adjacency lists, length = vertex_count */
} Graph;

Graph *graph_create(size_t vertex_count, int directed);
void graph_free(Graph *g);
int graph_add_vertex(Graph *g); /* returns new vertex index or -1 on failure */
int graph_add_edge(Graph *g, int u, int v, int weight); /* weight can be 1 for unweighted */
int graph_remove_edge(Graph *g, int u, int v);

/* Breadth-first search: fills parent and distance (edge count) arrays of length vertex_count. */
int graph_bfs(const Graph *g, int source, int *parent, int *distance);

/* Depth-first search (iterative): returns order in the supplied array (len out param). */
int graph_dfs(const Graph *g, int source, int *parent, int *order, int *order_len);

/* Dijkstra shortest paths for non-negative weights. distance uses int; returns 0 on success. */
int graph_dijkstra(const Graph *g, int source, int *parent, int *distance);

#endif /* GRAPH_H */
