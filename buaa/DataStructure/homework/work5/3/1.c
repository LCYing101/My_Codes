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
typedef struct Node
{
    int l, m, r;
    int id, flow;
} Node;
Node node[500];
int fc[100][100];
int cnt, h_max = -1;
int cmp(const void *a, const void *b)
{
    Node *na = (Node *)a, *nb = (Node *)b;
    if (na->flow != nb->flow)
        return na->flow < nb->flow ? 1 : -1;
    if (na->id != nb->id)
        return na->id > nb->id ? 1 : -1;
    return 0;
}
void visit(Node rt, int h)
{
    h_max = max(h, h_max);
    if (rt.l)
    {
        if (rt.l < 100)
            fc[h][++fc[h][0]] = rt.l;
        else
            visit(node[rt.l], h + 1);
    }
    if (rt.m)
    {
        if (rt.m < 100)
            fc[h][++fc[h][0]] = rt.m;
        else
            visit(node[rt.m], h + 1);
    }
    if (rt.r)
    {
        if (rt.r < 100)
            fc[h][++fc[h][0]] = rt.r;
        else
            visit(node[rt.r], h + 1);
    }
}
void solve()
{
    int R, tmp;
    while (scanf("%d", &R) != EOF && R != -1)
    {
        node[R].l = node[R].m = node[R].r = 0;
        node[R].l = qread();

        tmp = qread();
        if (tmp == -1)
            continue;
        node[R].m = tmp;

        tmp = qread();
        if (tmp == -1)
            continue;
        node[R].r = tmp;

        tmp = qread();
    }
    F3(i,100,300) node[i].id = i;
    cnt = 1;
    while (scanf("%d %d", &node[cnt].id, &node[cnt].flow) == 2)
        cnt++;
    // node 1~cnt-1是登机口 >=100是分叉
    qsort(node + 1, cnt - 1, sizeof(Node), cmp);

    visit(node[100],1);

    int arr[500], num = 0;
    F3(i, 1, h_max)
    {
        // fc[i][0]
        F3(j, 1, fc[i][0])
        {
            arr[++num] = fc[i][j];
        }
    }
    // arr[1 ~ num]
    F3(i, 1, num)
    {
        printf("%d->%d\n", node[i].id,arr[i]);
    }
}
int main()
{
    solve();
    return 0;
}