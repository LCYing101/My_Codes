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

// main code
#define maxn (int)2e5 + 5
#define maxa (int)1e6 + 5
int a[maxn], f[maxa], n, k;
void init()
{
    n = read(), k = read();
    F(n)
    a[i] = read();
}
ll check(int m) // 美丽度<=m的所有子列数
{
    if (m == 0)
        return 0;
    if (m >= n)
        return (n * (n + 1)) / 2;
    memset(f, 0, sizeof(f)); // 记录频率
    // F3(i,0,n+1) f[i] = 0;
    int p1 = 1, p2 = 1, dif = 1;
    f[a[1]]++;
    ll ans = 1;
    while (p2 < n)
    { // ++p2 如果dif > m , ++p1
        // 移动p2
        ++p2;
        if (!f[a[p2]])
            dif++;
        ++f[a[p2]];
        // 结算p2的移动
        if (dif <= m)           // 分类更新ans 是否需要更新p1
            ans += p2 - p1 + 1; // 只有p2有贡献
        else
        {
            while (dif > m)
            {
                --f[a[p1]];
                if (!f[a[p1]])
                    dif--; // 新p1被之前答案覆盖了
                p1++;
            }
            ans += p2 - p1 + 1;
            // 贡献只有new p2
        }
    }
    return ans;
}
int f1[maxa], f2[maxa];
void find(int ret, int m) // 找美丽度为m的第ret个子列
{
    memset(f1, 0, sizeof(f1));
    // F3(i,0,n) f1[i] = 0;
    memset(f2, 0, sizeof(f2));
    // F3(i,0,n) f2[i] = 0;
    int p1 = 1, p2 = 1, p3 = 1, dif = 1, cnt, mdif;
    f1[a[1]]++, f2[a[1]]++;
    while (dif < m)
    {
        ++p2;
        if (!f1[a[p2]])
        {
            dif++; // 移动p2
        }
        ++f1[a[p2]], ++f2[a[p2]];
    }
    p3 = p2, mdif = dif;
    while (p3 < n && f2[a[p3 + 1]])
        f2[a[++p3]]++;
    cnt = p3 - p2 + 1;
    while (cnt != ret)
    {
        // 每次移动p1 更新p2 p3 并维护cnt
        f1[a[p1]]--, f2[a[p1]]--;
        if (!f1[a[p1]])
            dif--;
        if (!f2[a[p1]])
            mdif--;
        p1++;
        //
        while (dif < m && p2 < n)
        {
            if (!f1[a[++p2]])
                dif++;
            f1[a[p2]]++;
        }
        while (mdif < m && p3 < n)
        {
            if (!f2[a[++p3]])
                mdif++;
            f2[a[p3]]++;
        }
        while (p3 < n && f2[a[p3 + 1]])
        f2[a[++p3]]++;
        if (cnt + p3 - p2 + 1 < ret)
            cnt += p3 - p2 + 1;
        else
        {
            write(p1), putchar(' '), write(p2 + ret - 1 - cnt), putchar('\n');
            return;
        }
    }
    write(p1), putchar(' '), write(p2 + ret - 1), putchar('\n');
    return;
}
void solve()
{
    init();
    int l = 1, r = n;
    while (l < r)
    {
        int mid = mid(l, r);
        // printf("check(%d)=%lld\n", mid, check(mid));
        if (check(mid) >= k)
            r = mid;
        else
            l = mid + 1;
    }
    int ret = k - check(l - 1);
    // printf("l=%d ret=%d\n", l, ret);
    find(ret, l);
    // find (ret).th subarray of (l)beauty points, that's ans;
}

int main()
{
    int tt;
    tt = read();
    while (tt--)
        solve();
    return 0;
}