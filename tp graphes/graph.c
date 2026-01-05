#include "graph.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ensure_capacity(EdgeList *list, size_t needed)
{
    if (list->capacity >= needed)
    {
        return 0;
    }
    size_t new_capacity = list->capacity == 0 ? 4 : list->capacity * 2;
    while (new_capacity < needed)
    {
        new_capacity *= 2;
    }
    Edge *new_data = (Edge *)realloc(list->data, new_capacity * sizeof(Edge));
    if (!new_data)
    {
        return -1;
    }
    list->data = new_data;
    list->capacity = new_capacity;
    return 0;
}

Graph *graph_create(size_t vertex_count, int directed)
{
    Graph *g = (Graph *)calloc(1, sizeof(Graph));
    if (!g)
    {
        return NULL;
    }
    g->adj = (EdgeList *)calloc(vertex_count, sizeof(EdgeList));
    if (!g->adj)
    {
        free(g);
        return NULL;
    }
    g->vertex_count = vertex_count;
    g->directed = directed ? 1 : 0;
    return g;
}

void graph_free(Graph *g)
{
    if (!g)
    {
        return;
    }
    if (g->adj)
    {
        for (size_t i = 0; i < g->vertex_count; ++i)
        {
            free(g->adj[i].data);
        }
        free(g->adj);
    }
    free(g);
}

int graph_add_vertex(Graph *g)
{
    if (!g)
    {
        return -1;
    }
    size_t new_count = g->vertex_count + 1;
    EdgeList *new_adj = (EdgeList *)realloc(g->adj, new_count * sizeof(EdgeList));
    if (!new_adj)
    {
        return -1;
    }
    g->adj = new_adj;
    memset(&g->adj[new_count - 1], 0, sizeof(EdgeList));
    g->vertex_count = new_count;
    return (int)(new_count - 1);
}

static int append_edge(EdgeList *list, int to, int weight)
{
    if (ensure_capacity(list, list->size + 1) != 0)
    {
        return -1;
    }
    list->data[list->size].to = to;
    list->data[list->size].weight = weight;
    list->size += 1;
    return 0;
}

int graph_add_edge(Graph *g, int u, int v, int weight)
{
    if (!g || u < 0 || v < 0 || (size_t)u >= g->vertex_count || (size_t)v >= g->vertex_count)
    {
        return -1;
    }
    if (append_edge(&g->adj[u], v, weight) != 0)
    {
        return -1;
    }
    if (!g->directed)
    {
        if (append_edge(&g->adj[v], u, weight) != 0)
        {
            return -1;
        }
    }
    return 0;
}

static int remove_from_list(EdgeList *list, int v)
{
    for (size_t i = 0; i < list->size; ++i)
    {
        if (list->data[i].to == v)
        {
            list->data[i] = list->data[list->size - 1];
            list->size -= 1;
            return 0;
        }
    }
    return -1;
}

int graph_remove_edge(Graph *g, int u, int v)
{
    if (!g || u < 0 || v < 0 || (size_t)u >= g->vertex_count || (size_t)v >= g->vertex_count)
    {
        return -1;
    }
    if (remove_from_list(&g->adj[u], v) != 0)
    {
        return -1;
    }
    if (!g->directed)
    {
        remove_from_list(&g->adj[v], u);
    }
    return 0;
}

int graph_bfs(const Graph *g, int source, int *parent, int *distance)
{
    if (!g || source < 0 || (size_t)source >= g->vertex_count || !parent || !distance)
    {
        return -1;
    }
    size_t n = g->vertex_count;
    for (size_t i = 0; i < n; ++i)
    {
        parent[i] = -1;
        distance[i] = INT_MAX;
    }
    int *queue = (int *)malloc(n * sizeof(int));
    if (!queue)
    {
        return -1;
    }
    size_t head = 0, tail = 0;
    queue[tail++] = source;
    distance[source] = 0;
    while (head < tail)
    {
        int u = queue[head++];
        const EdgeList *adj = &g->adj[u];
        for (size_t i = 0; i < adj->size; ++i)
        {
            int v = adj->data[i].to;
            if (distance[v] == INT_MAX)
            {
                distance[v] = distance[u] + 1;
                parent[v] = u;
                queue[tail++] = v;
            }
        }
    }
    free(queue);
    return 0;
}

int graph_dfs(const Graph *g, int source, int *parent, int *order, int *order_len)
{
    if (!g || source < 0 || (size_t)source >= g->vertex_count || !parent || !order || !order_len)
    {
        return -1;
    }
    size_t n = g->vertex_count;
    for (size_t i = 0; i < n; ++i)
    {
        parent[i] = -1;
    }
    int *stack = (int *)malloc(n * sizeof(int));
    int *visited = (int *)calloc(n, sizeof(int));
    if (!stack || !visited)
    {
        free(stack);
        free(visited);
        return -1;
    }
    size_t top = 0;
    stack[top++] = source;
    int idx = 0;
    parent[source] = -1; /* root marker */
    while (top > 0)
    {
        int u = stack[--top];
        if (visited[u])
        {
            continue; /* already processed */
        }
        order[idx++] = u;
        visited[u] = 1;
        const EdgeList *adj = &g->adj[u];
        for (size_t i = 0; i < adj->size; ++i)
        {
            int v = adj->data[i].to;
            if (!visited[v])
            {
                parent[v] = u;
                stack[top++] = v;
            }
        }
    }
    free(stack);
    free(visited);
    *order_len = idx;
    return 0;
}

typedef struct
{
    int vertex;
    int dist;
} HeapItem;

static void heap_swap(HeapItem *a, HeapItem *b)
{
    HeapItem tmp = *a;
    *a = *b;
    *b = tmp;
}

static void heap_sift_up(HeapItem *heap, size_t idx)
{
    while (idx > 0)
    {
        size_t parent = (idx - 1) / 2;
        if (heap[parent].dist <= heap[idx].dist)
        {
            break;
        }
        heap_swap(&heap[parent], &heap[idx]);
        idx = parent;
    }
}

static void heap_sift_down(HeapItem *heap, size_t size, size_t idx)
{
    while (1)
    {
        size_t left = idx * 2 + 1;
        size_t right = idx * 2 + 2;
        size_t smallest = idx;
        if (left < size && heap[left].dist < heap[smallest].dist)
        {
            smallest = left;
        }
        if (right < size && heap[right].dist < heap[smallest].dist)
        {
            smallest = right;
        }
        if (smallest == idx)
        {
            break;
        }
        heap_swap(&heap[idx], &heap[smallest]);
        idx = smallest;
    }
}

int graph_dijkstra(const Graph *g, int source, int *parent, int *distance)
{
    if (!g || source < 0 || (size_t)source >= g->vertex_count || !parent || !distance)
    {
        return -1;
    }
    size_t n = g->vertex_count;
    for (size_t i = 0; i < n; ++i)
    {
        parent[i] = -1;
        distance[i] = INT_MAX;
    }
    distance[source] = 0;

    HeapItem *heap = (HeapItem *)malloc(n * sizeof(HeapItem));
    int *in_heap = (int *)malloc(n * sizeof(int));
    if (!heap || !in_heap)
    {
        free(heap);
        free(in_heap);
        return -1;
    }
    for (size_t i = 0; i < n; ++i)
    {
        in_heap[i] = 1;
        heap[i].vertex = (int)i;
        heap[i].dist = distance[i];
    }
    size_t heap_size = n;
    /* Build heap */
    for (size_t i = heap_size / 2; i-- > 0;)
    {
        heap_sift_down(heap, heap_size, i);
    }

    while (heap_size > 0)
    {
        HeapItem min_item = heap[0];
        int u = min_item.vertex;
        int du = min_item.dist;
        heap[0] = heap[heap_size - 1];
        heap_size -= 1;
        heap_sift_down(heap, heap_size, 0);
        if (du == INT_MAX)
        {
            break; /* remaining vertices unreachable */
        }
        in_heap[u] = 0;
        const EdgeList *adj = &g->adj[u];
        for (size_t i = 0; i < adj->size; ++i)
        {
            int v = adj->data[i].to;
            int w = adj->data[i].weight;
            if (w < 0)
            {
                free(heap);
                free(in_heap);
                return -1; /* negative edge detected */
            }
            if (!in_heap[v])
            {
                continue;
            }
            if (du != INT_MAX && du + w < distance[v])
            {
                distance[v] = du + w;
                parent[v] = u;
                /* Decrease key: linear search to find index */
                for (size_t k = 0; k < heap_size; ++k)
                {
                    if (heap[k].vertex == v)
                    {
                        heap[k].dist = distance[v];
                        heap_sift_up(heap, k);
                        break;
                    }
                }
            }
        }
    }

    free(heap);
    free(in_heap);
    return 0;
}
