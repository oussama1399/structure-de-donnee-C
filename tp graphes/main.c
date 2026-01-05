#include "graph.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static void print_int_array(const char *label, const int *arr, size_t n)
{
    printf("%s:", label);
    for (size_t i = 0; i < n; ++i)
    {
        if (arr[i] == INT_MAX)
        {
            printf(" inf");
        }
        else
        {
            printf(" %d", arr[i]);
        }
    }
    printf("\n");
}

int main(void)
{
    /* Example: directed weighted graph with 5 vertices */
    Graph *g = graph_create(5, 1);
    if (!g)
    {
        fprintf(stderr, "Failed to create graph\n");
        return 1;
    }

    graph_add_edge(g, 0, 1, 2);
    graph_add_edge(g, 0, 2, 4);
    graph_add_edge(g, 1, 2, 1);
    graph_add_edge(g, 1, 3, 7);
    graph_add_edge(g, 2, 4, 3);
    graph_add_edge(g, 3, 4, 1);

    size_t n = g->vertex_count;
    int *parent = (int *)malloc(n * sizeof(int));
    int *distance = (int *)malloc(n * sizeof(int));
    int *order = (int *)malloc(n * sizeof(int));
    if (!parent || !distance || !order)
    {
        fprintf(stderr, "Allocation failure\n");
        graph_free(g);
        free(parent);
        free(distance);
        free(order);
        return 1;
    }

    printf("BFS depuis 0 (poids ignores):\n");
    if (graph_bfs(g, 0, parent, distance) == 0)
    {
        print_int_array("parent", parent, n);
        print_int_array("distance", distance, n);
    }

    printf("\nDFS depuis 0 (ordre de visite):\n");
    int order_len = 0;
    if (graph_dfs(g, 0, parent, order, &order_len) == 0)
    {
        printf("ordre:");
        for (int i = 0; i < order_len; ++i)
        {
            printf(" %d", order[i]);
        }
        printf("\n");
    }

    printf("\nDijkstra depuis 0 (poids non-negatifs):\n");
    if (graph_dijkstra(g, 0, parent, distance) == 0)
    {
        print_int_array("parent", parent, n);
        print_int_array("distance", distance, n);
    }

    free(parent);
    free(distance);
    free(order);
    graph_free(g);
    return 0;
}
