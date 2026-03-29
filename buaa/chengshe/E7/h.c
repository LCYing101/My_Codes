#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll read()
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
int n, k, a[200005];
bool flag[200005];
bool check(int m)
{ // 丰度为m 划分k个
    int s = 1, cnt = 0, curr = 1;
    // s 阶段起点 ; cnt 个数 ; curr 当前丰度
    flag[a[1]] = 1;
    F3(i, 2, n) // 维护s,cnt,curr,flag
    {
        if (curr >= m)
        {
            F3(j, s, i - 1)
            flag[a[j]] = 0;
            flag[a[i]] = 1;
            ++cnt, curr = 1, s = i;
        }
        if (cnt >= k)
        {
            F3(i, s, n)
            flag[a[i]] = 0;
            return true; // 维护flag出去时为0 不用memset
        }
        if (!flag[a[i]])
            flag[a[i]] = 1, curr++;
    }
    if (curr >= m)
    {
        F3(j, s, n)
        flag[a[j]] = 0;
        ++cnt, s = n;
    }
    if(cnt >= k)
    return true;
    F3(i, s, n)
    flag[a[i]] = 0;
    return false;
}
void solve()
{
    n = read(), k = read();
    int l = 1, r = n;
    F(n)
    {
        a[i] = read();
    }
    int mid, ans;
    while (l <= r)
    {
        mid = mid(l, r);
        if (check(mid))
            l = mid + 1, ans = mid;
        else
            r = mid - 1;
    }
    write(ans), putchar('\n');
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