#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define endl putchar('\n')
#define midl putchar(' ')
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll qread()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
void write(ll x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x < 10)
        putchar(x + '0');
    else
        write(x / 10), putchar(x % 10 + '0');
}
// 定义全局变量

// 存图 邻接矩阵
int adj[1000][1000];
// 存图 尾接法链式前向星
#define MAXE 100000
typedef struct edge
{
    int u, v, w, id;
} edge;
int n, e_cnt, cnt = 0;                 // 维护边的编号 0-based
int nxt[MAXE], head[MAXE], tail[MAXE]; // 记录的是边的编号
edge e[MAXE];
int cmp_edge(const void *a, const void *b) // 边权升序
{
    edge *ea = (edge *)a, *eb = (edge *)b;
    return ea->w < eb->w ? -1 : 1;
}
void add_edge(int u, int v, int w, int id) // 尾接法 保存加边顺序的信息
{
    e[cnt].id = id, e[cnt].u = u, e[cnt].v = v, e[cnt].w = w;
    if (head[u] == -1)
        head[u] = tail[u] = cnt;
    else
        nxt[tail[u]] = cnt, tail[u] = cnt;
    cnt++;
}
// 枚举边 for(int idx = head[u];idx != -1;idx = nxt[u])

void dijkstra(int s_id, int t_id)
{
    int dis[1000], pre[1000]; // 记录单源距离和前导节点
    bool vis[1000];           // 记录是否已更新
    memset(dis, 0x3f, sizeof(dis)), memset(pre, -1, sizeof(pre)), memset(vis, 0, sizeof(vis));
    // 初始化数组
    dis[s_id] = 0;
    F3(i, 0, n)
    {
        // 寻找未访问节点中距源点最小的节点u
        int u = -1;
        int min_dis = INF;
        F3(j, 0, n)
        if (!vis[j] && dis[j] < min_dis)
            min_dis = dis[j], u = j;
        if (u == -1 || u == t_id)
            break;
        // 用u更新邻接节点 邻接矩阵版本 边不存在值为0 
        vis[u] = 1;
        F3(i, 0, n)
        if (!vis[i] && dis[u] + 1 < dis[i] && adj[u][i])
            dis[i] = dis[u] + adj[u][i], pre[i] = u;
        // 邻接表版本
        for(int idx = head[u];idx != -1;idx = nxt[u])
        {
            int v = e[idx].v,w = e[idx].w;
            if(!vis[v] && dis[u] + w < dis[v])
                dis[v] = dis[u] + w,pre[v] = u;
        }
    }
}



// kruskal 并查集版
// 并查集部分

// 记得初始化！
int fa[MAXE];
void init(){ F3(i,0,n) fa[i] = i; }
int find(int a) { return fa[a] == a ? (a) : (fa[a] = find(fa[a])); }
bool merge(int a, int b) // 返回是否合并成功
{
    int f_a = find(a), f_b = find(b);
    if (f_a != f_b)
    {
        fa[f_a] = f_b;
        return true;
    }
    return false;
}

// core
void kruskal()
{
    int q[1000],q_cnt = 0;
    qsort(e, 2 * e_cnt, sizeof(edge), cmp_edge); // 注意无向图边数*2
    int part = 0; // 边数
    int min_cost = 0; // 记录边权和
    F3(i, 0, 2 * e_cnt - 1)
    {
        if (part == n - 1)
            break;
        int u = e[i].u, v = e[i].v, w = e[i].w, id = e[i].id;
        if (!merge(u, v))
            continue;
        part++;
        min_cost += w;
        q[q_cnt++] = id; // 队列记录边的信息
    }
}

//
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
void solve()
{
}
int main()
{
    solve();
    return 0;
}