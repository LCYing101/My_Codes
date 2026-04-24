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
// 定义全局变量
typedef struct
{
    int id, type, s;
} Customer;
Customer queue[10000];
int tt = -1, hh = 0;
int n, arr[10000], ans[10000];
void solve()
{
    n = qread();
    F(n)
    arr[i] = qread();
    int cnt = 0;
    F3(i, 1, n)
    F3(j, 1, arr[i])
    queue[++tt].id = ++cnt, queue[tt].type = qread(), queue[tt].s = i; // 把所有人先排队
    int curr_wait = 0, served = 0, curr_t = 1;
    int w_t[10] = {0, 0, 0, 0, 0, 0, 0, 0}, W = 3;
    while (served <= tt)
    {
        // 结算服务时间
        F3(i, 1, 5)
        if (w_t[i])
            w_t[i]--;
        // 新客户 判断新增
        if (curr_t <= n)
        {
            F3(i, 1, arr[curr_t])
            {
                curr_wait++;
                if (W < 5 && curr_wait >= 7 * W)
                    W++;
            }
        }
        // 判断出队和减少队列 结算等待时间
        F3(i, 1, W)
        if (!w_t[i] && curr_wait)
        {
            Customer head = queue[hh++];
            w_t[i] = head.type;
            curr_wait--, served++;
            ans[head.id] = curr_t - head.s;
            while (W > 3 && curr_wait < 7 * W)
                W--;
        }
        curr_t++;
    }

    F3(i, 1, cnt)
    printf("%d : %d\n", i, ans[i]);
}
int main()
{
    solve();
    return 0;
}