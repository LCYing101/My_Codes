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
    int val;
} Node;
Node *new_Node(int val)
{
    Node *p = (Node *)malloc(sizeof(Node));
    p->next = p->pre = NULL, p->val = val;
    return p;
}
// 如果是比较插入链表 如升序 且不维护tail
Node *insert_cmp(Node *list, Node *p)
{
    if (p->val < list->val)
    {
        p->next = list, list->pre = p;
        return p;
    }
    Node *tmp = list;
    while (tmp->next)
    {
        if (p->val >= tmp->next->val) // 同值放最后
            tmp = tmp->next;
        else
            break;
    }
    // tmp p tmp->next
    p->pre = tmp, p->next = tmp->next;
    if (p->pre)
        p->pre->next = p;
    if (p->next)
        p->next->pre = p;
    return list;
}
void solve()
{
    Node *list = NULL, *tail = NULL, *tmp;
    // 初始化指针
    tmp = new_Node(qread());

    // 插入tmp到表尾
    if (list == NULL)
    {
        list = tail = tmp, tail->next = list, list->pre = tail;
    }
    else
    {
        tmp->pre = tail, tmp->next = list, tmp->pre->next = tmp, tmp->next->pre = tmp;
        tail = tmp;
    }
    // 删除tmp
    tmp->pre->next = tmp->next, tmp->next->pre = tmp->pre;

    // 记得判空指针
}
int main()
{
    solve();
    return 0;
}