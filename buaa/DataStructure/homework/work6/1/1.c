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
int adj[105][105], n, edge_cnt;
bool vis[105];
void dfs(int u)
{
    write(u), midl;
    vis[u] = 1;
    F3(v, 0, n - 1)
    {
        if (vis[v] || !adj[u][v])
            continue;
        dfs(v);
    }
}
void bfs(int u)
{
    int que[105], tail = 0, head = 0; // head指向已经删除的节点
    int in_que[105];
    memset(in_que, 0, sizeof(in_que));
    que[++tail] = u, in_que[u] = 1;
    while (tail > head)
    {
        int top = que[++head];
        in_que[top] = 0, vis[top] = 1, write(top), midl;
        F3(v, 0, n - 1)
        {
            if (vis[v] || !adj[top][v] || in_que[v])
                continue;
            que[++tail] = v, in_que[v] = 1;
        }
    }
}
void solve()
{
    n = qread(), edge_cnt = qread();
    int t1, t2;
    F(edge_cnt)
    {
        t1 = qread(), t2 = qread();
        adj[t1][t2] = 1, adj[t2][t1] = 1;
    }
    int to_del = qread();
    // 顶点编号0-based 0~n-1
    // 从0开始 编号升序dfs
    memset(vis, 0, sizeof(vis));
    dfs(0), endl;
    memset(vis, 0, sizeof(vis));
    bfs(0), endl;
    // 删边
    F3(i, 0, n - 1)
    {
        adj[to_del][i] = adj[i][to_del] = 0;
    }
    //
    memset(vis, 0, sizeof(vis));
    dfs(0), endl;
    memset(vis, 0, sizeof(vis));
    bfs(0), endl;
}
int main()
{
    solve();
    return 0;
}