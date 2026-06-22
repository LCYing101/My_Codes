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
typedef struct Node // 双向循环链表
{
    struct Node *next, *pre;
    int pos; // 块起始位置
    int len; // 块长度
} Node;
Node *list = NULL, *tail = NULL;
//初始化Node
void Node_init(Node *ptr){
    ptr->pos = qread(), ptr->len = qread(), ptr->next = ptr->pre = NULL;
}
// 从表中删除ptr 不再维护list和tail
void list_delete(Node *ptr)
{
    ptr->pre->next = ptr->next, ptr->next->pre = ptr->pre;
}
// 插入ptr到表尾
void list_insert(Node *ptr)
{
    if (list == NULL)
    {
        list = tail = ptr, ptr->next = ptr->pre = list;
        return;
    }
    tail->next = ptr, ptr->pre = tail, tail = ptr;
    list->pre = ptr, ptr->next = list;
}
void solve()
{
    int n = qread(); // 当前空闲块个数
    Node *tmp;
    F3(i, 1, n)
    {
        tmp = (Node *)malloc(sizeof(Node));
        Node_init(tmp);
        list_insert(tmp);
    }

    int try;
    Node *crt = list;//list tail没用了
    while (try = qread() && try != -1)
    {
        if (crt == NULL)
            break;
        bool find = false;
        tmp = crt;
        do
        {
            if (tmp->len >= try)
            {
                crt = tmp;
                find = true;
                break;
            }
            tmp = tmp->next;
        } while (tmp != crt);

        if (!find)
            continue;

        if (crt->len > try)
            crt->len -= try;
        else
            crt = crt->next, list_delete(crt->pre);
    }

    if (crt == NULL)
        return;
    tmp = crt;
    do
    {
        printf("%d %d\n", tmp->pos, tmp->len);
        tmp = tmp->next;
    } while (tmp != crt);
}
int main()
{
    solve();
    return 0;
}