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
    int w;
    struct Node *pre, *next;
} Node;
int sum = 0;
Node *new_Node(int val)
{
    Node *p = (Node *)malloc(sizeof(Node));
    p->next = p->pre = NULL, p->w = val;
    return p;
}
Node *insert(Node *list, int w)
{
    Node *p = new_Node(w);

    if (list == NULL)
        return p;
    if (p->w < list->w)
    {
        p->next = list, list->pre = p;
        return p;
    }
    Node *tmp = list;
    while (tmp->next && p->w >= tmp->next->w)
        tmp = tmp->next;
    // tmp->next不存在 或 tmp->next->w小
    if (!tmp->next)
    {
        tmp->next = p, p->pre = tmp->next;
        return list;
    }
    p->next = tmp->next, p->pre = tmp, p->next->pre = p, p->pre->next = p;
    return list;
}
Node *sell(Node *list, int w)
{
    if (list->w >= w)
    {
        list->w -= w;
        if (list->w)
            return list;
        else
        {
            list->next->pre = NULL;
            return list->next;
        }
    }
    Node *tmp = list;
    while (tmp != NULL)
    {
        if (tmp->w < w)
        {
            w -= tmp->w;
            tmp = tmp->next;
        }
        else if (tmp->w == w)
        {
            if(tmp->next)
            tmp->next->pre = NULL;
            return tmp->next;
        }
        else
        {
            list = tmp->next;
            list = insert(list, tmp->w - w);
            return list;
        }
    }
    return NULL;
}
Node *rong(Node *list)
{
    Node *tmp = list;
    int add = 0;
    while (tmp)
    {
        if (tmp->w < 10)
            add += tmp->w, tmp = tmp->next;
        else
            break;
    }
    list = tmp;
    list = insert(list, add);
    return list;
}
void solve()
{
    int tmp = qread();
    Node *list = NULL;
    while (tmp != 999999)
    {
        if (tmp > 0)
        {
            sum += tmp;
            list = insert(list, tmp);
        }
        else if (tmp < 0)
        {
            tmp = -tmp;
            if (tmp < sum)
                list = sell(list, tmp);
            else if (tmp == sum)
                list = NULL;
        }
        else
        {
            if (list->w < 10)
                list = rong(list);
        }
        tmp = qread();
    }

    if (!list)
        return;
    Node *tt = list;
    while (tt)
        write(tt->w), putchar(' '), tt = tt->next;
    endl;
}
int main()
{
    solve();
    return 0;
}