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
void solve()
{
    ll t = read();
    char ch[100], ans[100];
    memset(ch, '0', sizeof(ch));
    memset(ans, '0', sizeof(ans));
    int _cnt = 0;
    while (t > 0)
    {
        if (t % 2)
            ch[_cnt] = '1';
        else
            ch[_cnt] = '0';
        _cnt++;
        t >>= 1;
    }
    // ch[_cnt] = '\0';
    // scanf("%s",ch);
    // printf("ch=%s\n",ch);
    int cnt = 0;
    ans[3] = ch[0], ans[5] = ch[1], ans[6] = ch[2], ans[7] = ch[3];
    F3(i, 9, 15)
    ans[i] = ch[i - 5];
    F3(i, 17, 31)
    ans[i] = ch[i - 6];
    F3(i, 33, 63)
    ans[i] = ch[i - 7];

    bool is_one = 0;
    for (int i = 3; i <= 63; i += 2)
    {
        if (ans[i] == '1')
            is_one = 1 - is_one;
    }
    if (is_one)
        ans[1] = '1', is_one = 0;

    for (int i = 3; i <= 63; i++)
    {
        if ((i >> 1) & 1 && ans[i] == '1')
            is_one = 1 - is_one;
    }
    if (is_one)
        ans[2] = '1', is_one = 0;

    for (int i = 5; i <= 63; i++)
    {
        if ((i >> 2) & 1 && ans[i] == '1')
            is_one = 1 - is_one;
    }
    if (is_one)
        ans[4] = '1', is_one = 0;

    for (int i = 9; i <= 63; i++)
    {
        if ((i >> 3) & 1 && ans[i] == '1')
            is_one = 1 - is_one;
    }
    if (is_one)
        ans[8] = '1', is_one = 0;

    for (int i = 17; i <= 63; i++)
    {
        if ((i >> 4) & 1 && ans[i] == '1')
            is_one = 1 - is_one;
    }
    if (is_one)
        ans[16] = '1', is_one = 0;

    for (int i = 33; i <= 63; i++)
    {
        if ((i >> 5) & 1 && ans[i] == '1')
            is_one = 1 - is_one;
    }
    if (is_one)
        ans[32] = '1', is_one = 0;
    for (int i = 1; i <= 63; i++)
    {
        if (ans[i] == '1')
            is_one = 1 - is_one;
    }
    if (is_one)
        ans[0] = '1';
    ull _ans = 0;
    F3(i, 0, 63)
    {
        if (ans[i] == '1')
            _ans += (ull)1 << i;
    }
    printf("%llu\n", _ans);
}
int main()
{
    int n = read();
    while (n--)
    {
        solve();
    }
    return 0;
}