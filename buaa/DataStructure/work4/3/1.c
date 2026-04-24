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
typedef struct
{
    char name[25];       // 函数名
    char called[15][25]; // 调用的子函数名列表
    int num_called;      // 调用的不重复子函数数量
} Func;
Func table[205];
int cnt = 0;
int stack[300], stacnt = 0;
void _plus(int idx)
{
    // table[stack[stacnt]].called 多一个调用函数 table[idx].name
    bool flag = 0;
    int top = stack[stacnt];
    F3(i, 1, table[top].num_called)
    {
        if (strcmp(table[top].called[i], table[idx].name) == 0)
        {
            flag = 1;
            break;
        }
    }
    if (!flag)
    {
        (table[top].num_called)++;
        strcpy(table[top].called[table[top].num_called], table[idx].name);
    }
}
void solve()
{
    char ch[100];
    int opt;
    while (scanf("%d", &opt) == 1)
    {
        if (opt == 8)
        {
            scanf("%s",ch);
            // 函数在table中的下标
            int idx = -1;
            bool flag = 0;
            F3(i, 1, cnt)
            {
                if (strcmp(table[i].name, ch) == 0)
                {
                    flag = 1, idx = i;
                    break;
                }
            }
            if (!flag)
            {
                strcpy(table[++cnt].name, ch);
                table[cnt].num_called = 0;
                idx = cnt;
            }

            // 模拟调用栈

            if (!stacnt)
                stack[++stacnt] = idx;
            else
            {
                // func[stack[stacnt]] 多一个调用函数
                _plus(idx);
                stack[++stacnt] = idx;
            }
        }
        else if (opt == 0)
        {
            if (stacnt)
                stacnt--;
        }
    }
    F3(i, 1, cnt)
    {
        int num = table[i].num_called;
        if (!num)
            continue;
        printf("%s:", table[i].name);
        printf("%s", table[i].called[1]);
        F3(j, 2, num)
        printf(",%s", table[i].called[j]);
        endl;
    }
}
int main()
{
    solve();
    return 0;
}