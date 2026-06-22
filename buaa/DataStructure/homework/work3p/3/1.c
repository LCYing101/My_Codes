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
    struct Node *next;
    int w;
} Node;
void solve()
{
    int n = qread();
    Node *list = NULL, *tail = NULL;
    F(n)
    {
        Node *ptr = malloc(sizeof(Node));
        ptr->next = NULL, ptr->w = qread();
        if (list == NULL)
            list = tail = ptr, tail->next = list;
        else
            tail->next = ptr, tail = ptr, tail->next = list;
    }

    Node *tmp = list, *min_pos;
    while (list->next != list)
    {
        int _min = INF;
        do
        {
            // printf("%d ",tmp->w);
            if (tmp->w < _min)
            {
                _min = tmp->w;
                min_pos = tmp;
                // printf("%d ", _min);
            }
            tmp = tmp->next;
        } while (tmp != list); // 找一圈最小值
        // 输出这个环
        tmp = list;
        do
        {
            printf("%d ", tmp->w);
            tmp = tmp->next;
        } while (tmp != min_pos->next);
        endl;
        // --end
        Node *ttmp = list;
        while (ttmp->next != min_pos)
            ttmp = ttmp->next;
        ttmp->next = min_pos->next, list = min_pos->next;
        tmp = list;
    }
    printf("%d \n", tmp->w);
    endl;
}
int main()
{
    solve();
    return 0;
}