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
    struct Node *next, *pre;
    int pos; // 块起始位置
    int len; // 块长度
} Node;
void solve()
{
    int n = qread();                       // 当前空闲块个数
    Node *list = NULL, *tail = NULL, *tmp; // 循环链表
    // 初始化链表
    F3(i, 1, n)
    {
        tmp = (Node *)malloc(sizeof(Node));
        tmp->pos = qread(), tmp->len = qread(), tmp->next = tmp->pre = NULL;
        if (list == NULL)
        {
            list = tail = tmp, tail->next = list, list->pre = list;
        }
        else
        {
            tmp->pre = tail, tail->next = tmp, tail = tmp;
            tmp->next = list, list->pre = tmp;
        }
    }
    // 处理内存申请
    int try;
    Node *crt = list;
    while (scanf("%d", &try) && try != -1)
    {
        if (crt == NULL)
            break;
        // 寻找合适的空闲块
        bool find = 0;
        tmp = crt;
        do
        {
            if (tmp->len >= try)
            {
                crt = tmp;
                find = 1;
                break;
            }
            tmp = tmp->next;
        } while (tmp != crt);

        if (!find)
            continue;
        // 更新空闲块
        if (crt->len > try)
            crt->len -= try;
        else
        {
            tmp = crt->next;
            crt->pre->next = crt->next, crt->next->pre = crt->pre;
            crt = tmp;
        }
    }

    if (list == NULL)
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