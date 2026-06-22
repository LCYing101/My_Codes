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
    int pos, sz;
    struct Node *pre, *next;
} Node;
void solve()
{
    int n = qread();
    Node *list = NULL, *tail = NULL, *tmp;
    F(n)
    {
        tmp = (Node *)malloc(sizeof(Node));
        tmp->next = tmp->pre = NULL;
        tmp->pos = qread(), tmp->sz = qread();
        if (!list)
        {
            list = tail = tmp, tmp->next = tmp->pre = tmp;
        }
        else
        {
            tmp->pre = tail, tmp->next = list, tmp->pre->next = tmp, tmp->next->pre = tmp;
            tail = tmp;
        }
    }
    int query;
    Node *curr = list;
    while (scanf("%d", &query) != EOF && query != -1)
    {
        Node *tmp = curr;
        bool find = 0;
        do
        {
            if (tmp->sz >= query)
            {
                find = 1;
                break;
            }
            else
                tmp = tmp->next;
        } while (tmp != curr);
        if (!find)
            continue;
        if (tmp->sz > query)
            tmp->sz -= query, curr = tmp;
        else
        {
            tmp->pre->next = tmp->next, tmp->next->pre = tmp->pre, curr = tmp->next;
        }
    }
    tmp = curr;
    if (!tmp)
        return;
    do
    {
        write(tmp->pos), putchar(' '), write(tmp->sz),endl;
        tmp = tmp->next;
    } while (tmp != curr);
}
int main()
{
    solve();
    return 0;
}