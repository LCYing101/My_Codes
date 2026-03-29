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
ll n, m, a[3050], to[3050], cnt[3050], all_ans;
int main()
{
    n = read(), m = read();
    F(n)
    a[i] = read();
    to[1] = a[1], cnt[1]++;
    ll crt = 1;
    F3(i, 2, n)
    {
        if (a[i] != to[crt])
            to[++crt] = a[i];
        cnt[crt]++;
    }
    // F3(i, 1, crt)
    // printf("to[%d]=%lld cnt[%d]=%lld \n", i, to[i], i, cnt[i]);
    F3(i, 1, crt - 2)
    {
        // to[i] to[i+1]
        ll ret = m - to[i] - to[i + 1];
        if (ret <= to[i + 1])
            break;
        if (ret > to[crt])
            continue;

        ll l = i + 2, r = crt, mid, ans;
        while (l <= r)
        {
            mid = (l + r) >> 1;
            if (to[mid] <= ret)
                l = mid + 1, ans = mid;
            else
                r = mid - 1;
        }
        // ans可能是to[i] to[i+1]对应的答案
        // all_ans += cnt[i] * cnt[i+1] * cnt[ans]
        F3(j, i + 1, crt - 1)
        {
            // to[i] and to[j] 对应的值
            ll ret1 = m - to[i] - to[j];
            if (ret1 <= 0)
                break;
            while (to[ans] > ret1 && ans >= j)
            {
                ans--;
            }
            if (ans == j - 1)
                break;
            // to[ans]<=ret1
            if (ret1 == to[ans])
            {
                all_ans += cnt[i] * cnt[j] * cnt[ans];
                // printf("%d %d %d\n", i, j, ans);
            }
        }
    }
    F3(i, 1, crt)
    {
        if (cnt[i] == 1) // C(2,cnt[i])
            continue;    // all_ans += (cnt[i]*(cnt[i]-1)/2)*cnt[ans]
        ll ret = m - 2 * to[i];
        ll ans;
        F3(j, 1, crt)
        if (i == j)
            continue;
        else
        {
            if (to[j] == ret)
            {
                all_ans += (cnt[i] * (cnt[i] - 1) / 2) * cnt[j];
                break;
            }
        }
        // if (to[ans] == ret)
        //     all_ans += (cnt[i] * (cnt[i] - 1) / 2) * cnt[ans];
    }

    F3(i, 1, crt)
    {
        if (to[i] * 3 == m && cnt[i] >= 3)
            all_ans += (cnt[i] * (cnt[i] - 1) * (cnt[i] - 2)) / 6;
    }
    write(all_ans), putchar('\n');
    return 0;
}