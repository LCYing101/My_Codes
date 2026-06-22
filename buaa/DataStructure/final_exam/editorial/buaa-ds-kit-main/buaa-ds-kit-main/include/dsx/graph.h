#ifndef DSX_GRAPH_H
#define DSX_GRAPH_H

#include <stdlib.h>

#include "common.h"

#define DSX_DECLARE_GRAPH(Prefix, VertexType, WeightType, equal_vertex, INF)   \
    typedef struct Prefix##_EdgeNode {                                         \
        int adjvex;                                                            \
        WeightType weight;                                                     \
        struct Prefix##_EdgeNode* next;                                        \
    } Prefix##_EdgeNode;                                                       \
                                                                               \
    typedef struct Prefix##_VertexNode {                                       \
        VertexType data;                                                       \
        Prefix##_EdgeNode* first;                                              \
    } Prefix##_VertexNode;                                                     \
                                                                               \
    typedef struct Prefix##_Graph {                                            \
        Prefix##_VertexNode* vertices;                                         \
        int vertex_count;                                                      \
        int capacity;                                                          \
    } Prefix##_Graph;                                                          \
                                                                               \
    typedef struct Prefix##_MstEdge {                                          \
        int from;                                                              \
        int to;                                                                \
        WeightType weight;                                                     \
    } Prefix##_MstEdge;                                                        \
                                                                               \
    static inline DsxStatus Prefix##_init(Prefix##_Graph* g, int capacity) {   \
        int i;                                                                 \
        if (g == 0 || capacity < 0) return DSX_INVALID;                        \
        g->vertices = capacity > 0                                             \
                          ? (Prefix##_VertexNode*)malloc(                      \
                                sizeof(Prefix##_VertexNode) * (size_t)capacity \
                            )                                                  \
                          : 0;                                                 \
        if (capacity > 0 && g->vertices == 0) return DSX_NOMEM;                \
        g->vertex_count = 0;                                                   \
        g->capacity = capacity;                                                \
        for (i = 0; i < capacity; i++) g->vertices[i].first = 0;               \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline void Prefix##_destroy(Prefix##_Graph* g) {                   \
        int i;                                                                 \
        Prefix##_EdgeNode* p;                                                  \
        Prefix##_EdgeNode* next;                                               \
        if (g == 0) return;                                                    \
        for (i = 0; i < g->vertex_count; i++) {                                \
            p = g->vertices[i].first;                                          \
            while (p != 0) {                                                   \
                next = p->next;                                                \
                free(p);                                                       \
                p = next;                                                      \
            }                                                                  \
        }                                                                      \
        free(g->vertices);                                                     \
        g->vertices = 0;                                                       \
        g->vertex_count = 0;                                                   \
        g->capacity = 0;                                                       \
    }                                                                          \
                                                                               \
    static inline int Prefix##_find_vertex(                                    \
        Prefix##_Graph* g, VertexType value                                    \
    ) {                                                                        \
        int i;                                                                 \
        if (g == 0) return -1;                                                 \
        for (i = 0; i < g->vertex_count; i++)                                  \
            if (equal_vertex(g->vertices[i].data, value)) return i;            \
        return -1;                                                             \
    }                                                                          \
                                                                               \
    static inline DsxStatus _##Prefix##_reserve(                               \
        Prefix##_Graph* g, int capacity                                        \
    ) {                                                                        \
        Prefix##_VertexNode* next;                                             \
        int i;                                                                 \
        if (g == 0 || capacity < g->vertex_count) return DSX_INVALID;          \
        if (capacity <= g->capacity) return DSX_OK;                            \
        next = (Prefix##_VertexNode*)realloc(                                  \
            g->vertices, sizeof(Prefix##_VertexNode) * (size_t)capacity        \
        );                                                                     \
        if (next == 0) return DSX_NOMEM;                                       \
        g->vertices = next;                                                    \
        for (i = g->capacity; i < capacity; i++) g->vertices[i].first = 0;     \
        g->capacity = capacity;                                                \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_add_vertex(                               \
        Prefix##_Graph* g, VertexType value, int* index_out                    \
    ) {                                                                        \
        int idx;                                                               \
        DsxStatus status;                                                      \
        if (g == 0) return DSX_INVALID;                                        \
        idx = Prefix##_find_vertex(g, value);                                  \
        if (idx >= 0) {                                                        \
            if (index_out != 0) *index_out = idx;                              \
            return DSX_OK;                                                     \
        }                                                                      \
        if (g->vertex_count >= g->capacity) {                                  \
            status = _##Prefix##_reserve(                                      \
                g, g->capacity == 0 ? 4 : g->capacity * 2                      \
            );                                                                 \
            if (status != DSX_OK) return status;                               \
        }                                                                      \
        idx = g->vertex_count++;                                               \
        g->vertices[idx].data = value;                                         \
        g->vertices[idx].first = 0;                                            \
        if (index_out != 0) *index_out = idx;                                  \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus _##Prefix##_append_edge(                           \
        Prefix##_Graph* g, int from, int to, WeightType weight                 \
    ) {                                                                        \
        Prefix##_EdgeNode* edge;                                               \
        Prefix##_EdgeNode* p;                                                  \
        if (g == 0 || from < 0 || to < 0 || from >= g->vertex_count            \
            || to >= g->vertex_count)                                          \
            return DSX_INVALID;                                                \
        if (weight < (WeightType)0) return DSX_INVALID;                        \
        edge = (Prefix##_EdgeNode*)malloc(sizeof(Prefix##_EdgeNode));          \
        if (edge == 0) return DSX_NOMEM;                                       \
        edge->adjvex = to;                                                     \
        edge->weight = weight;                                                 \
        edge->next = 0;                                                        \
        if (g->vertices[from].first == 0) g->vertices[from].first = edge;      \
        else {                                                                 \
            p = g->vertices[from].first;                                       \
            while (p->next != 0) p = p->next;                                  \
            p->next = edge;                                                    \
        }                                                                      \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_add_directed_edge(                        \
        Prefix##_Graph* g, VertexType from, VertexType to, WeightType weight   \
    ) {                                                                        \
        int i, j;                                                              \
        DsxStatus status;                                                      \
        status = Prefix##_add_vertex(g, from, &i);                             \
        if (status != DSX_OK) return status;                                   \
        status = Prefix##_add_vertex(g, to, &j);                               \
        if (status != DSX_OK) return status;                                   \
        return _##Prefix##_append_edge(g, i, j, weight);                       \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_add_undirected_edge(                      \
        Prefix##_Graph* g, VertexType a, VertexType b, WeightType weight       \
    ) {                                                                        \
        int i, j;                                                              \
        DsxStatus status;                                                      \
        status = Prefix##_add_vertex(g, a, &i);                                \
        if (status != DSX_OK) return status;                                   \
        status = Prefix##_add_vertex(g, b, &j);                                \
        if (status != DSX_OK) return status;                                   \
        status = _##Prefix##_append_edge(g, i, j, weight);                     \
        if (status != DSX_OK) return status;                                   \
        return _##Prefix##_append_edge(g, j, i, weight);                       \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_dfs_from(                                   \
        Prefix##_Graph* g,                                                     \
        int v,                                                                 \
        char visited[],                                                        \
        void (*visit)(int, const VertexType*, void*),                          \
        void* ctx                                                              \
    ) {                                                                        \
        Prefix##_EdgeNode* p;                                                  \
        visited[v] = 1;                                                        \
        visit(v, &g->vertices[v].data, ctx);                                   \
        for (p = g->vertices[v].first; p != 0; p = p->next)                    \
            if (!visited[p->adjvex])                                           \
                _##Prefix##_dfs_from(g, p->adjvex, visited, visit, ctx);       \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_dfs(                                      \
        Prefix##_Graph* g,                                                     \
        int start,                                                             \
        void (*visit)(int, const VertexType*, void*),                          \
        void* ctx                                                              \
    ) {                                                                        \
        char* visited;                                                         \
        if (g == 0 || visit == 0 || start < 0 || start >= g->vertex_count)     \
            return DSX_INVALID;                                                \
        visited = (char*)calloc((size_t)g->vertex_count, sizeof(char));        \
        if (visited == 0) return DSX_NOMEM;                                    \
        _##Prefix##_dfs_from(g, start, visited, visit, ctx);                   \
        free(visited);                                                         \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_bfs(                                      \
        Prefix##_Graph* g,                                                     \
        int start,                                                             \
        void (*visit)(int, const VertexType*, void*),                          \
        void* ctx                                                              \
    ) {                                                                        \
        char* visited;                                                         \
        int* queue;                                                            \
        int front = 0, rear = 0, v;                                            \
        Prefix##_EdgeNode* p;                                                  \
        if (g == 0 || visit == 0 || start < 0 || start >= g->vertex_count)     \
            return DSX_INVALID;                                                \
        visited = (char*)calloc((size_t)g->vertex_count, sizeof(char));        \
        queue = (int*)malloc(                                                  \
            sizeof(int) * (size_t)(g->vertex_count > 0 ? g->vertex_count : 1)  \
        );                                                                     \
        if (visited == 0 || queue == 0) {                                      \
            free(visited);                                                     \
            free(queue);                                                       \
            return DSX_NOMEM;                                                  \
        }                                                                      \
        visited[start] = 1;                                                    \
        queue[rear++] = start;                                                 \
        while (front < rear) {                                                 \
            v = queue[front++];                                                \
            visit(v, &g->vertices[v].data, ctx);                               \
            for (p = g->vertices[v].first; p != 0; p = p->next) {              \
                if (!visited[p->adjvex]) {                                     \
                    visited[p->adjvex] = 1;                                    \
                    queue[rear++] = p->adjvex;                                 \
                }                                                              \
            }                                                                  \
        }                                                                      \
        free(visited);                                                         \
        free(queue);                                                           \
        return DSX_OK;                                                         \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_prim(                                     \
        Prefix##_Graph* g,                                                     \
        int start,                                                             \
        Prefix##_MstEdge out[],                                                \
        int* out_count,                                                        \
        WeightType* total                                                      \
    ) {                                                                        \
        char* used;                                                            \
        WeightType* minw;                                                      \
        int* parent;                                                           \
        int i, j, k = -1, count = 0;                                           \
        WeightType best;                                                       \
        Prefix##_EdgeNode* p;                                                  \
        if (g == 0 || out == 0 || out_count == 0 || total == 0 || start < 0    \
            || start >= g->vertex_count)                                       \
            return DSX_INVALID;                                                \
        used = (char*)calloc((size_t)g->vertex_count, sizeof(char));           \
        minw =                                                                 \
            (WeightType*)malloc(sizeof(WeightType) * (size_t)g->vertex_count); \
        parent = (int*)malloc(sizeof(int) * (size_t)g->vertex_count);          \
        if (used == 0 || minw == 0 || parent == 0) {                           \
            free(used);                                                        \
            free(minw);                                                        \
            free(parent);                                                      \
            return DSX_NOMEM;                                                  \
        }                                                                      \
        for (i = 0; i < g->vertex_count; i++) {                                \
            minw[i] = (INF);                                                   \
            parent[i] = -1;                                                    \
        }                                                                      \
        minw[start] = (WeightType)0;                                           \
        *total = (WeightType)0;                                                \
        for (i = 0; i < g->vertex_count; i++) {                                \
            best = (INF);                                                      \
            k = -1;                                                            \
            for (j = 0; j < g->vertex_count; j++)                              \
                if (!used[j] && minw[j] < best) {                              \
                    best = minw[j];                                            \
                    k = j;                                                     \
                }                                                              \
            if (k < 0) break;                                                  \
            used[k] = 1;                                                       \
            if (parent[k] >= 0) {                                              \
                out[count].from = parent[k];                                   \
                out[count].to = k;                                             \
                out[count].weight = minw[k];                                   \
                *total += minw[k];                                             \
                count++;                                                       \
            }                                                                  \
            for (p = g->vertices[k].first; p != 0; p = p->next) {              \
                if (!used[p->adjvex] && p->weight < minw[p->adjvex]) {         \
                    minw[p->adjvex] = p->weight;                               \
                    parent[p->adjvex] = k;                                     \
                }                                                              \
            }                                                                  \
        }                                                                      \
        free(used);                                                            \
        free(minw);                                                            \
        free(parent);                                                          \
        *out_count = count;                                                    \
        return count == g->vertex_count - 1 ? DSX_OK : DSX_INVALID;            \
    }                                                                          \
                                                                               \
    static inline int _##Prefix##_uf_find(int parent[], int x) {               \
        if (parent[x] != x)                                                    \
            parent[x] = _##Prefix##_uf_find(parent, parent[x]);                \
        return parent[x];                                                      \
    }                                                                          \
                                                                               \
    static inline int _##Prefix##_uf_union(                                    \
        int parent[], int rank[], int a, int b                                 \
    ) {                                                                        \
        int ra = _##Prefix##_uf_find(parent, a);                               \
        int rb = _##Prefix##_uf_find(parent, b);                               \
        if (ra == rb) return 0;                                                \
        if (rank[ra] < rank[rb]) parent[ra] = rb;                              \
        else if (rank[ra] > rank[rb]) parent[rb] = ra;                         \
        else {                                                                 \
            parent[rb] = ra;                                                   \
            rank[ra]++;                                                        \
        }                                                                      \
        return 1;                                                              \
    }                                                                          \
                                                                               \
    static inline void _##Prefix##_sort_edges(                                 \
        Prefix##_MstEdge edges[], int n                                        \
    ) {                                                                        \
        int i, j, d;                                                           \
        Prefix##_MstEdge tmp;                                                  \
        for (i = 0; i < n - 1; i++) {                                          \
            d = i;                                                             \
            for (j = i + 1; j < n; j++)                                        \
                if (edges[j].weight < edges[d].weight) d = j;                  \
            if (d != i) {                                                      \
                tmp = edges[d];                                                \
                edges[d] = edges[i];                                           \
                edges[i] = tmp;                                                \
            }                                                                  \
        }                                                                      \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_kruskal(                                  \
        Prefix##_Graph* g,                                                     \
        Prefix##_MstEdge out[],                                                \
        int* out_count,                                                        \
        WeightType* total                                                      \
    ) {                                                                        \
        Prefix##_MstEdge* edges;                                               \
        Prefix##_EdgeNode* p;                                                  \
        int edge_count = 0, i, count = 0;                                      \
        int* parent;                                                           \
        int* rank;                                                             \
        if (g == 0 || out == 0 || out_count == 0 || total == 0)                \
            return DSX_INVALID;                                                \
        for (i = 0; i < g->vertex_count; i++)                                  \
            for (p = g->vertices[i].first; p != 0; p = p->next)                \
                if (i < p->adjvex) edge_count++;                               \
        edges = (Prefix##_MstEdge*)malloc(                                     \
            sizeof(Prefix##_MstEdge)                                           \
            * (size_t)(edge_count > 0 ? edge_count : 1)                        \
        );                                                                     \
        parent = (int*)malloc(                                                 \
            sizeof(int) * (size_t)(g->vertex_count > 0 ? g->vertex_count : 1)  \
        );                                                                     \
        rank = (int*)calloc(                                                   \
            (size_t)(g->vertex_count > 0 ? g->vertex_count : 1), sizeof(int)   \
        );                                                                     \
        if (edges == 0 || parent == 0 || rank == 0) {                          \
            free(edges);                                                       \
            free(parent);                                                      \
            free(rank);                                                        \
            return DSX_NOMEM;                                                  \
        }                                                                      \
        edge_count = 0;                                                        \
        for (i = 0; i < g->vertex_count; i++) {                                \
            parent[i] = i;                                                     \
            for (p = g->vertices[i].first; p != 0; p = p->next) {              \
                if (i < p->adjvex) {                                           \
                    edges[edge_count].from = i;                                \
                    edges[edge_count].to = p->adjvex;                          \
                    edges[edge_count].weight = p->weight;                      \
                    edge_count++;                                              \
                }                                                              \
            }                                                                  \
        }                                                                      \
        _##Prefix##_sort_edges(edges, edge_count);                             \
        *total = (WeightType)0;                                                \
        for (i = 0; i < edge_count && count < g->vertex_count - 1; i++) {      \
            if (_##Prefix##_uf_union(                                          \
                    parent, rank, edges[i].from, edges[i].to                   \
                )) {                                                           \
                out[count++] = edges[i];                                       \
                *total += edges[i].weight;                                     \
            }                                                                  \
        }                                                                      \
        free(edges);                                                           \
        free(parent);                                                          \
        free(rank);                                                            \
        *out_count = count;                                                    \
        return count == g->vertex_count - 1 ? DSX_OK : DSX_INVALID;            \
    }                                                                          \
                                                                               \
    static inline DsxStatus Prefix##_dijkstra(                                 \
        Prefix##_Graph* g, int start, WeightType dist[], int prev[]            \
    ) {                                                                        \
        char* found;                                                           \
        int i, j, v = -1;                                                      \
        WeightType best;                                                       \
        Prefix##_EdgeNode* p;                                                  \
        if (g == 0 || dist == 0 || prev == 0 || start < 0                      \
            || start >= g->vertex_count)                                       \
            return DSX_INVALID;                                                \
        found = (char*)calloc((size_t)g->vertex_count, sizeof(char));          \
        if (found == 0) return DSX_NOMEM;                                      \
        for (i = 0; i < g->vertex_count; i++) {                                \
            dist[i] = (INF);                                                   \
            prev[i] = -1;                                                      \
        }                                                                      \
        dist[start] = (WeightType)0;                                           \
        for (i = 0; i < g->vertex_count; i++) {                                \
            best = (INF);                                                      \
            v = -1;                                                            \
            for (j = 0; j < g->vertex_count; j++)                              \
                if (!found[j] && dist[j] < best) {                             \
                    best = dist[j];                                            \
                    v = j;                                                     \
                }                                                              \
            if (v < 0) break;                                                  \
            found[v] = 1;                                                      \
            for (p = g->vertices[v].first; p != 0; p = p->next) {              \
                if (p->weight < (WeightType)0) {                               \
                    free(found);                                               \
                    return DSX_INVALID;                                        \
                }                                                              \
                if (!found[p->adjvex] && dist[v] != (INF)                      \
                    && dist[v] + p->weight < dist[p->adjvex]) {                \
                    dist[p->adjvex] = dist[v] + p->weight;                     \
                    prev[p->adjvex] = v;                                       \
                }                                                              \
            }                                                                  \
        }                                                                      \
        free(found);                                                           \
        return DSX_OK;                                                         \
    }

#endif
