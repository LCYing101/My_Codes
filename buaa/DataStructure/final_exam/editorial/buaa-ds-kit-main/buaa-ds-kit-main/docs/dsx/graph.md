# `dsx/graph.h`

## 总览

`dsx/graph.h` 用 `DSX_DECLARE_GRAPH` 生成邻接表图类型和常用图算法。生成的图支持自动扩容添加顶点、添加有向边或无向边、DFS、BFS、Prim、Kruskal 和 Dijkstra。

```c
#include "dsx/graph.h"
```

边权必须为非负值。`INF` 参数用于表示不可达距离，通常应选择一个明显大于所有可能路径长度的值。

| 类别 | 名称 | 说明 |
| --- | --- | --- |
| 宏 | `DSX_DECLARE_GRAPH(Prefix, VertexType, WeightType, equal_vertex, INF)` | 生成图类型和算法 |
| 生成结构体 | `Prefix_EdgeNode` | 邻接表边结点 |
| 生成结构体 | `Prefix_VertexNode` | 顶点结点 |
| 生成结构体 | `Prefix_Graph` | 图对象 |
| 生成结构体 | `Prefix_MstEdge` | 最小生成树输出边 |
| 生成函数 | `Prefix_init()` | 初始化图 |
| 生成函数 | `Prefix_destroy()` | 销毁图 |
| 生成函数 | `Prefix_find_vertex()` | 按顶点值查找顶点下标 |
| 生成函数 | `Prefix_add_vertex()` | 添加顶点 |
| 生成函数 | `Prefix_add_directed_edge()` | 添加有向边 |
| 生成函数 | `Prefix_add_undirected_edge()` | 添加无向边 |
| 生成函数 | `Prefix_dfs()` | 深度优先遍历 |
| 生成函数 | `Prefix_bfs()` | 广度优先遍历 |
| 生成函数 | `Prefix_prim()` | Prim 最小生成树 |
| 生成函数 | `Prefix_kruskal()` | Kruskal 最小生成树 |
| 生成函数 | `Prefix_dijkstra()` | Dijkstra 单源最短路 |

## API 参考

### `DSX_DECLARE_GRAPH(Prefix, VertexType, WeightType, equal_vertex, INF)`

生成一个邻接表图及其算法函数。

参数：

| 参数 | 说明 |
| --- | --- |
| `Prefix` | 生成类型和函数名前缀 |
| `VertexType` | 顶点保存的数据类型 |
| `WeightType` | 边权和距离类型 |
| `equal_vertex` | 顶点相等判断，调用形式为 `equal_vertex(a, b)` |
| `INF` | 表示不可达距离的权值常量 |

`equal_vertex` 返回非零表示两个顶点值代表同一个顶点。添加边时，如果端点顶点值不存在，函数会自动添加顶点。

### `Prefix_EdgeNode`

```c
typedef struct Prefix_EdgeNode {
    int adjvex;
    WeightType weight;
    struct Prefix_EdgeNode* next;
} Prefix_EdgeNode;
```

邻接表边结点。`adjvex` 是目标顶点下标，`weight` 是边权，`next` 指向同一起点的下一条边。

### `Prefix_VertexNode`

```c
typedef struct Prefix_VertexNode {
    VertexType data;
    Prefix_EdgeNode* first;
} Prefix_VertexNode;
```

顶点结点。`data` 保存顶点值，`first` 指向该顶点的第一条出边。

### `Prefix_Graph`

```c
typedef struct Prefix_Graph {
    Prefix_VertexNode* vertices;
    int vertex_count;
    int capacity;
} Prefix_Graph;
```

图对象。`vertices` 是顶点数组，`vertex_count` 是当前顶点数，`capacity` 是顶点数组容量。

### `Prefix_MstEdge`

```c
typedef struct Prefix_MstEdge {
    int from;
    int to;
    WeightType weight;
} Prefix_MstEdge;
```

最小生成树算法输出的边。`from` 和 `to` 都是顶点下标，不是顶点值。

### `Prefix_init()`

```c
DsxStatus Prefix_init(Prefix_Graph* g, int capacity);
```

初始化图。

参数：`g` 为图对象，`capacity` 为初始顶点容量，可为 `0`。

返回值：成功返回 `DSX_OK`；`g == NULL` 或 `capacity < 0` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_destroy()`

```c
void Prefix_destroy(Prefix_Graph* g);
```

释放所有边结点和顶点数组，并把图置为空状态。

参数：`g` 为图对象；传入 `NULL` 时不做任何操作。

返回值：无。

### `Prefix_find_vertex()`

```c
int Prefix_find_vertex(Prefix_Graph* g, VertexType value);
```

按顶点值查找顶点下标。

参数：`g` 为图对象，`value` 为目标顶点值。

返回值：找到时返回 `[0, vertex_count - 1]` 范围内的下标；未找到或 `g == NULL` 返回 `-1`。

### `Prefix_add_vertex()`

```c
DsxStatus Prefix_add_vertex(
    Prefix_Graph* g,
    VertexType value,
    int* index_out
);
```

添加顶点。若相等顶点已经存在，不会重复添加。

参数：`g` 为图对象，`value` 为顶点值，`index_out` 不为 `NULL` 时接收顶点下标。

返回值：成功返回 `DSX_OK`；`g == NULL` 返回 `DSX_INVALID`；扩容失败返回 `DSX_NOMEM`。

### `Prefix_add_directed_edge()`

```c
DsxStatus Prefix_add_directed_edge(
    Prefix_Graph* g,
    VertexType from,
    VertexType to,
    WeightType weight
);
```

添加有向边 `from -> to`。端点顶点不存在时会自动添加。

参数：`g` 为图对象，`from` 和 `to` 为顶点值，`weight` 为边权。

返回值：成功返回 `DSX_OK`；图无效或 `weight < 0` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_add_undirected_edge()`

```c
DsxStatus Prefix_add_undirected_edge(
    Prefix_Graph* g,
    VertexType a,
    VertexType b,
    WeightType weight
);
```

添加无向边，会同时插入 `a -> b` 和 `b -> a` 两条邻接表边。

参数：`g` 为图对象，`a` 和 `b` 为顶点值，`weight` 为边权。

返回值：成功返回 `DSX_OK`；图无效或 `weight < 0` 返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_dfs()`

```c
DsxStatus Prefix_dfs(
    Prefix_Graph* g,
    int start,
    void (*visit)(int, const VertexType*, void*),
    void* ctx
);
```

从顶点下标 `start` 开始做深度优先遍历。

参数：

| 参数 | 说明 |
| --- | --- |
| `g` | 图对象 |
| `start` | 起点顶点下标 |
| `visit` | 访问回调，参数为顶点下标、顶点值地址、用户上下文 |
| `ctx` | 用户上下文 |

返回值：成功返回 `DSX_OK`；参数无效或起点越界返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_bfs()`

```c
DsxStatus Prefix_bfs(
    Prefix_Graph* g,
    int start,
    void (*visit)(int, const VertexType*, void*),
    void* ctx
);
```

从顶点下标 `start` 开始做广度优先遍历。

参数与 `Prefix_dfs()` 相同。

返回值：成功返回 `DSX_OK`；参数无效或起点越界返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_prim()`

```c
DsxStatus Prefix_prim(
    Prefix_Graph* g,
    int start,
    Prefix_MstEdge out[],
    int* out_count,
    WeightType* total
);
```

使用 Prim 算法计算最小生成树。该函数适用于无向连通图；通常应配合 `Prefix_add_undirected_edge()` 使用。

参数：

| 参数 | 说明 |
| --- | --- |
| `g` | 图对象 |
| `start` | 起点顶点下标 |
| `out` | 输出边数组，容量至少为 `vertex_count - 1` |
| `out_count` | 接收输出边数 |
| `total` | 接收总权值 |

返回值：成功返回 `DSX_OK`；参数无效、起点越界或图不连通返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_kruskal()`

```c
DsxStatus Prefix_kruskal(
    Prefix_Graph* g,
    Prefix_MstEdge out[],
    int* out_count,
    WeightType* total
);
```

使用 Kruskal 算法计算最小生成树。实现只收集 `from < to` 的邻接表边，因此适合由 `Prefix_add_undirected_edge()` 添加的无向图。

参数：

| 参数 | 说明 |
| --- | --- |
| `g` | 图对象 |
| `out` | 输出边数组，容量至少为 `vertex_count - 1` |
| `out_count` | 接收输出边数 |
| `total` | 接收总权值 |

返回值：成功返回 `DSX_OK`；参数无效或图不连通返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

### `Prefix_dijkstra()`

```c
DsxStatus Prefix_dijkstra(
    Prefix_Graph* g,
    int start,
    WeightType dist[],
    int prev[]
);
```

使用 Dijkstra 算法计算从起点到所有顶点的最短距离。

参数：

| 参数 | 说明 |
| --- | --- |
| `g` | 图对象 |
| `start` | 起点顶点下标 |
| `dist` | 输出距离数组，长度至少为 `vertex_count` |
| `prev` | 输出前驱下标数组，长度至少为 `vertex_count` |

返回值：成功返回 `DSX_OK`；参数无效、起点越界或发现负权边返回 `DSX_INVALID`；内存不足返回 `DSX_NOMEM`。

调用后，不可达顶点的 `dist[i]` 为 `INF`，`prev[i]` 为 `-1`。起点的 `dist[start]` 为 `0`，`prev[start]` 为 `-1`。

## 示例

### 创建无向图并遍历

```c
#include <stdio.h>
#include "dsx/graph.h"

static inline int int_equal(int a, int b) {
    return a == b;
}

DSX_DECLARE_GRAPH(IntGraph, int, int, int_equal, 1000000000)

static void print_vertex(int index, const int* value, void* ctx) {
    (void)ctx;
    printf("%d:%d\n", index, *value);
}

int main(void) {
    IntGraph_Graph g;
    int start;

    if (IntGraph_init(&g, 0) != DSX_OK) {
        return 1;
    }

    IntGraph_add_undirected_edge(&g, 1, 2, 5);
    IntGraph_add_undirected_edge(&g, 2, 3, 7);
    start = IntGraph_find_vertex(&g, 1);

    if (start >= 0) {
        IntGraph_bfs(&g, start, print_vertex, 0);
    }

    IntGraph_destroy(&g);
    return 0;
}
```

### 计算最小生成树

```c
#include "dsx/graph.h"

static inline int int_equal(int a, int b) {
    return a == b;
}

DSX_DECLARE_GRAPH(IntGraph, int, int, int_equal, 1000000000)

int main(void) {
    IntGraph_Graph g;
    IntGraph_MstEdge edges[8];
    int count;
    int total;

    IntGraph_init(&g, 0);
    IntGraph_add_undirected_edge(&g, 1, 2, 4);
    IntGraph_add_undirected_edge(&g, 1, 3, 2);
    IntGraph_add_undirected_edge(&g, 2, 3, 1);

    if (IntGraph_kruskal(&g, edges, &count, &total) != DSX_OK) {
        IntGraph_destroy(&g);
        return 1;
    }

    IntGraph_destroy(&g);
    return total == 3 ? 0 : 1;
}
```

### 计算单源最短路

```c
#include "dsx/graph.h"

static inline int int_equal(int a, int b) {
    return a == b;
}

DSX_DECLARE_GRAPH(IntGraph, int, int, int_equal, 1000000000)

int main(void) {
    IntGraph_Graph g;
    int dist[4];
    int prev[4];
    int start;

    IntGraph_init(&g, 0);
    IntGraph_add_directed_edge(&g, 1, 2, 5);
    IntGraph_add_directed_edge(&g, 1, 3, 2);
    IntGraph_add_directed_edge(&g, 3, 2, 1);

    start = IntGraph_find_vertex(&g, 1);
    if (start >= 0) {
        IntGraph_dijkstra(&g, start, dist, prev);
    }

    IntGraph_destroy(&g);
    return 0;
}
```
