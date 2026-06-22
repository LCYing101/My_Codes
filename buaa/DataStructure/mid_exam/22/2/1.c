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
    int val, cnt;
    struct Node *pre, *next;
} Node;
int cmp_cnt = 0;
void solve()
{
    int n = qread();
    Node *list = NULL, *tail = NULL, *p;
    int tmp;
    F(n)
    {
        int tmp = qread();

        bool find = 0;
        p = list;
        while (p)
        {
            cmp_cnt++;
            if (p->val == tmp)
            {
                find = 1;
                break;
            }
            p = p->next;
        }
        if (find)
        {
            p->cnt++;
            if (p == list)
                continue;
            if (p == tail)
            {
                p->pre->next = NULL, tail = p->pre;
                p->pre = NULL, p->next = list, list = p;
                continue;
            }
            p->next->pre = p->pre, p->pre->next = p->next;
            p->pre = NULL, p->next = list,list->pre = p;
            list = p;
        }
        else
        {
            p = (Node *)malloc(sizeof(Node));
            p->pre = p->next = NULL, p->val = tmp, p->cnt = 1;
            if (!list)
            {
                list = tail = p;
                continue;
            }
            tail->next = p, p->pre = tail, tail = p;
        }
    }
    p = list;
    write(cmp_cnt),endl;
    int cnt = 0;
    while(cnt < 5 && p){
        cnt++;
        write(p->val),putchar(' '),write(p->cnt);
        endl;
        p = p->next;
    }
}
int main()
{
    solve();
    return 0;
}