#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll read()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f; // 别忘记标记的负数要乘进去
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
ll dis2(ll x1, ll y1, ll z1, ll x2, ll y2, ll z2)
{
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2) + (z1 - z2) * (z1 - z2);
}
int cmp(const void *a, const void *b)
{
    ll diff = *(ll *)a - *(ll *)b;
    if (diff > 0)
        return 1;
    if (diff < 0)
        return -1;
    return 0;
}
void solve()
{
    int points[10][5];
    F(8)
    F3(j, 0, 2)
    points[i][j] = read();

    int flag = 1;
    F3(i, 1, 8)
    {

        ll dis[10];

        int idx = 0;
        F3(j, 1, 8)
        {
            if (i == j)
                continue;
            dis[idx++] = dis2(points[i][0], points[i][1], points[i][2],
                              points[j][0], points[j][1], points[j][2]);
        }
        qsort(dis, 7, sizeof(ll), cmp);


        if (dis[0] == 0)
        {
            flag = 0;
            break;
        }
        if (dis[0] != dis[1] || dis[0] != dis[2] ||
            dis[1] != dis[2])
        {
            flag = 0;
            break;
        }
        if (dis[3] != dis[4] || dis[3] != dis[5] ||
            dis[4] != dis[5])
        {
            flag = 0;
            break;
        }
        if (dis[3] != 2 * dis[0])
        {
            flag = 0;
            break;
        }
        if (dis[6] != 3 * dis[0])
        {
            flag = 0;
            break;
        }
    }

    if (flag)
        printf("cubic\n");
    else
        printf("non-cubic\n");
}
int main()
{
    int tt = read();
    while (tt--)
    {
        solve();
    }
    return 0;
}