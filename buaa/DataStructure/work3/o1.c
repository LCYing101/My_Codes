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
// #define int long long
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
typedef struct node
{
    struct node *next;
    int x1, y1, x2, y2, cnt;
} node;
//
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
void solve()
{
    int n = qread();
    node *Node = (node *)malloc((n + 5) * sizeof(node));
    F(n)
    {
        Node[i].cnt = 1, Node[i].next = NULL;
        Node[i].x1 = qread(), Node[i].y1 = qread();
        Node[i].x2 = qread(), Node[i].y2 = qread();
    }
    F3(i, 1, n)
    {
        F3(j, 1, n)
        {
            if (i == j)
                continue;
            if (Node[i].x2 == Node[j].x1 && Node[i].y2 == Node[j].y1)
            {
                Node[i].next = &Node[j];
                break;
            }
        }
    }
    int _max = 0, id = 1;
    F3(i, 1, n)
    {
        node *tmp = &Node[i];
        while (tmp->next != NULL)
            Node[i].cnt++, tmp = tmp->next;
        if (Node[i].cnt > _max)
            _max = Node[i].cnt, id = i;
    }
    printf("%d %d %d\n", _max, Node[id].x1, Node[id].y1);
}
signed main()
{
    solve();
    return 0;
}