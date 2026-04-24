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
    int w;
} Node;
Node *insertNode(Node *list, Node *ptr)
{
    if (list->w > ptr->w)
    {
        ptr->next = list, list->pre = ptr;
        list = ptr;
        return list;
    }
    Node *tmp = list;
    bool flag = 0;
    while (tmp->next != NULL)
    {
        if (tmp->next->w >= ptr->w)
        {
            ptr->next = tmp->next, tmp->next->pre = ptr;
            ptr->pre = tmp, tmp->next = ptr;
            flag = 1;
            break;
        }
        tmp = tmp->next;
    }
    if (!flag)
    {
        ptr->pre = tmp, tmp->next = ptr;
    }
    return list;
}
void solve()
{
    Node *list = NULL;
    int opt, sum = 0;
    while (scanf("%d", &opt))
    {
        if (opt == 999999)
            break;

        if (opt > 0)
        {
            // 购入opt
            sum += opt;
            Node *ptr = (Node *)malloc(sizeof(Node));
            ptr->next = ptr->pre = NULL, ptr->w = opt;
            if (list == NULL)
                list = ptr;
            else
                list = insertNode(list, ptr);
        }
        else if (opt < 0)
        {
            opt = -opt;
            if (sum < opt)
                continue;
            sum -= opt;
            if (sum == 0)
            {
                list = NULL;
                continue;
            }

            while (list != NULL)
            {
                // 当前可以抵全部白银
                if (list->w >= opt)
                {
                    list->w -= opt;
                    if (!list->w)
                        list = list->next;
                    break;
                }
                else
                {
                    opt -= list->w, list = list->next, list->pre = NULL;
                }
            }
        }
        else
        {
            // 整合
            if (list->w >= 10)
                continue;
            Node *tmp = list;
            int sum = 0;
            while (tmp != NULL && tmp->w < 10)
            {
                sum += tmp->w;
                tmp = tmp->next;
            }
            Node *ptr = malloc(sizeof(Node));
            ptr->next = ptr->pre = NULL, ptr->w = sum;
            // tmp跳到NULL或不满足的第一个节点上
            if (tmp == NULL)
            {
                list = ptr;
            }
            else
            {
                list = tmp;
                list = insertNode(list, ptr);
            }
        }
    }

    // 遍历输出list
    Node *tmp = list;
    while (tmp != NULL)
    {
        printf("%d ", tmp->w);
        tmp = tmp->next;
    }
    endl;
}
int main()
{
    solve();
    return 0;
}