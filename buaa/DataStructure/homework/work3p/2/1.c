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
    int w, cnt;
} Node;
void solve()
{
    int n = qread(),num=0;
    Node *list = NULL;
    F(n)
    {
        Node *ptr = malloc(sizeof(Node));
        ptr->next = ptr->pre = NULL, ptr->w = qread(), ptr->cnt = 1;
        if (list == NULL)
            list = ptr;
        else
        {
            Node *tmp = list;
            bool find = 0;
            while (1)
            {
                num++;
                if (tmp->w == ptr->w)
                {
                    find = 1;
                    break;
                }
                if(tmp->next == NULL) break;
                tmp = tmp->next;
            }
            if (!find)
            {
                //没找到 放表尾
                tmp->next = ptr, ptr->pre = tmp;
                continue;
            }
            else
            {
                //ptr没用了
                free(ptr);
                // 找到了 把tmp移动到链表头
                tmp->cnt++;
                // 如果在表头
                if (list == tmp)
                    continue;
                // 不在表头 tmp前后衔接
                tmp->pre->next = tmp->next;
                if (tmp->next)
                    tmp->next->pre = tmp->pre;
                // list衔接
                list->pre = tmp, tmp->next = list, list = tmp;
            }
        }
    }
    write(num);
    endl;
    int cnt = 0;
    Node *tmp = list;
    while(cnt < 5 && tmp){
        printf("%d %d\n",tmp->w,tmp->cnt);
        cnt++,tmp = tmp->next;
    }

}
int main()
{
    solve();
    return 0;
}