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
ll a[100005];
ll n, m;
int check(ll x)
{
    int cnt = 0;
    ll sum = 0;
    F3(i, 1, m)
    {
        if (a[i] >= x)
            cnt++;
        else
            sum += a[i];
    }
    if (sum >= x * (n - cnt))
        return 1;
    return 0;
}
int main()
{
    n = read(), m = read();
    ll sum = 0;
    F(m)
    {
        a[i] = read();
        sum += a[i];
    }
    ll l = 1, r = sum / n + 100;
    ll mid, ans;
    // F3(i,l,r) printf("check(%d)=%lld\n",i,check(i));
    while (l <= r)
    {
        ll mid = (l + r) >> 1;

        if (check(mid))
        {
            ans = mid,
            l = mid + 1;
        }
        else
        {
            r = mid - 1;
        }
    }
    write(ans);
    putchar('\n');
    return 0;
}