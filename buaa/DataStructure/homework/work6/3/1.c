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
// Graph
#define MAXE 100000
typedef struct edge
{
    int u, v, w, id;
} edge;
int n, e_cnt, cnt = 0;
int nxt[MAXE], head[MAXE], tail[MAXE];
edge e[MAXE];
int cmp(const void *a, const void *b)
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
// DSU
int fa[MAXE];
int find(int a) { return fa[a] == a ? (a) : (fa[a] = find(fa[a])); }
bool merge(int a, int b)
{
    int f_a = find(a), f_b = find(b);
    if (f_a != f_b)
    {
        fa[f_a] = f_b;
        return true;
    }
    return false;
}
// 
int int_cmp(const void *a, const void *b)
{
    int ia = *(int *)a, ib = *(int *)b;
    return ia < ib ? -1 : 1;
}
int q[MAXE], q_cnt = 0;
void solve()
{
    n = qread(), e_cnt = qread();
    F3(i, 0, n)
    fa[i] = i;
    int id, t1, t2, tmp;
    F(e_cnt)
    {
        id = qread(), t1 = qread(), t2 = qread(), tmp = qread();
        add_edge(t1, t2, tmp, id), add_edge(t2, t1, tmp, id);
    }
    qsort(e, 2 * e_cnt, sizeof(edge), cmp);
    int part = 0;
    int min_cost = 0;
    F3(i, 0, 2 * e_cnt - 1)
    {
        if (part == n - 1)
            break;
        int u = e[i].u, v = e[i].v, w = e[i].w, id = e[i].id;
        if (!merge(u, v))
            continue;
        part++;
        min_cost += w;
        q[q_cnt++] = id;
    }
    write(min_cost), endl;
    qsort(q, q_cnt, sizeof(int), int_cmp);
    F3(i, 0, q_cnt - 1)
    write(q[i]), midl;
    endl;
}
int main()
{
    solve();
    return 0;
}