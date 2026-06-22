#include <stdio.h>

#include "../../include/dsx/graph.h"

static int failures = 0;

#define CHECK(expr)                                                 \
    do {                                                            \
        if (!(expr)) {                                              \
            printf("FAIL: %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            failures++;                                             \
        }                                                           \
    } while (0)

static inline int int_equal(int a, int b) { return a == b; }

DSX_DECLARE_GRAPH(IntGraph, int, int, int_equal, 1000000000)

typedef struct VisitOrder {
    int data[16];
    int count;
} VisitOrder;

static void graph_visit(int index, const int* value, void* ctx) {
    VisitOrder* order = (VisitOrder*)ctx;
    (void)index;
    order->data[order->count++] = *value;
}

int main(void) {
    IntGraph_Graph g;
    VisitOrder order = {{0}, 0};
    IntGraph_MstEdge mst[8];
    int count = 0;
    int total = 0;
    int dist[8];
    int prev[8];

    CHECK(IntGraph_init(&g, 0) == DSX_OK);
    CHECK(IntGraph_add_undirected_edge(&g, 1, 2, 1) == DSX_OK);
    CHECK(IntGraph_add_undirected_edge(&g, 1, 3, 4) == DSX_OK);
    CHECK(IntGraph_add_undirected_edge(&g, 2, 3, 2) == DSX_OK);
    CHECK(IntGraph_add_undirected_edge(&g, 3, 4, 1) == DSX_OK);
    CHECK(IntGraph_bfs(&g, 0, graph_visit, &order) == DSX_OK);
    CHECK(order.count == 4);
    CHECK(order.data[0] == 1);
    order.count = 0;
    CHECK(IntGraph_dfs(&g, 0, graph_visit, &order) == DSX_OK);
    CHECK(order.count == 4);
    CHECK(IntGraph_prim(&g, 0, mst, &count, &total) == DSX_OK);
    CHECK(count == 3);
    CHECK(total == 4);
    CHECK(IntGraph_kruskal(&g, mst, &count, &total) == DSX_OK);
    CHECK(total == 4);
    CHECK(IntGraph_dijkstra(&g, 0, dist, prev) == DSX_OK);
    CHECK(dist[IntGraph_find_vertex(&g, 4)] == 4);
    CHECK(IntGraph_add_directed_edge(&g, 4, 5, -1) == DSX_INVALID);
    IntGraph_destroy(&g);

    return failures == 0 ? 0 : 1;
}
