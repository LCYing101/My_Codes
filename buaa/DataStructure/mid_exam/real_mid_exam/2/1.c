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
typedef struct Node
{
    struct Node *next, *pre;
    int xs, zs;
} Node;
Node *new_Node(int xs, int zs)
{
    Node *p = (Node *)malloc(sizeof(Node));
    p->next = p->pre = NULL, p->xs = xs, p->zs = zs;
    return p;
}
int cmp_cnt = 0;
void solve()
{
    Node *list = NULL, *p;
    int xs, zs;
    while (scanf("%d %d", &xs, &zs) != EOF)
    {
        if (xs == 0 && zs == -1)
            break;
        p = new_Node(xs, zs);
        if (list == NULL)
        {
            list = p;
            continue;
        }
        // zs降序
        Node *tmp = list, *last = NULL;
        bool merge = 0;
        while (tmp)
        {
            cmp_cnt++;
            // p在tmp之后
            if (p->zs < tmp->zs)
            {
                last = tmp;
                tmp = tmp->next;
                continue;
            }
            // 合并
            else if (tmp->zs == p->zs)
            {
                tmp->xs += p->xs;
                // 删除
                if (!tmp->xs)
                {
                    if (tmp == list)
                    {
                        list = tmp->next;
                        if (list)
                            list->pre = NULL;
                    }
                    else
                    {
                        if (tmp->pre)
                            tmp->pre->next = tmp->next;
                        if (tmp->next)
                            tmp->next->pre = tmp->pre;
                    }
                }
                merge = 1;
                break;
            }
            else
            {
                // p->zs > tmp->zs p应该插在tmp前面
                // tmp->pre p tmp
                if (tmp == list)
                {
                    p->next = list, list->pre = p;
                    list = p;
                    merge = 1;
                    break;
                }
                else
                {
                    p->next = tmp, p->pre = tmp->pre, p->next->pre = p, p->pre->next = p;
                    merge = 1;
                    break;
                }
            }
        }
        if (!merge)
            p->pre = last, last->next = p;
    }

    Node *tmp = list;
    while (tmp)
    {
        printf("%d %d\n", tmp->xs, tmp->zs);
        tmp = tmp->next;
    }
    write(cmp_cnt), endl;
}
int main()
{
    solve();
    return 0;
}