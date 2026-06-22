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

//
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
int n, e_cnt;
int cnt[2000];
bool vis[2000];
typedef struct edge
{
    int u, v,id;
} edge;
edge e[2000];
int head[2000], tail[2000], nxt[2000], e_crt = 0;
void init()
{
    memset(head, -1, sizeof(head));
    memset(tail, -1, sizeof(tail));
    memset(nxt, -1, sizeof(nxt));
}
void add_edge(int u, int v, int id)
{
    e[e_crt].u = u, e[e_crt].v = v, e[e_crt].id = id;
    // 尾接法维护链表
    if (head[u] == -1)
        head[u] = tail[u] = e_crt;
    else
        nxt[tail[u]] = e_crt, tail[u] = e_crt;
    e_crt++;
}

bool vis[2000];
int path[2000];
void dfs(int u, int dep)
{
    if (u == n - 1)
    {
        F3(i, 0, dep - 1)
        write(path[i]), midl;
        endl;
        return;
    }
    // path是边的编号
    vis[u] = 1;
    for (int i = head[u]; ~i; i = nxt[i])
    {
        int v = e[i].v;
        if (!vis[v])
            path[dep] = e[i].id, dfs(v, dep + 1);
    }
    vis[u] = 0;
}
void solve()
{
    init();
    n = qread(), e_cnt = qread();
    int id, t1, t2;
    F(e_cnt)
    {
        id = qread(), t1 = qread(), t2 = qread();
        add_edge(t1, t2, id), add_edge(t2, t1, id);
    }
    // 0起点 n-1终点
    dfs(0, 0);
}
int main()
{
    solve();
    return 0;
}