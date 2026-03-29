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
int bo[5], scoa, scob, scoc;
int main()
{
    ll m = read();
    F(m)
    {
        int a = read(), b = read(), c = read();
        if (a == b && b == c)
            continue;
        if (a != b && a != c && b != c)
            continue;
        bo[0] = bo[1] = bo[2] = 0;
        bo[a] = bo[b] = bo[c] = 1;
        if (bo[0] && bo[1])
        {
            if (a == 1)
                scoa++;
            if (b == 1)
                scob++;
            if (c == 1)
                scoc++;
        }
        else if (bo[0] && bo[2])
        {
            if (a == 0)
                scoa++;
            if (b == 0)
                scob++;
            if (c == 0)
                scoc++;
        }
        else
        {
            if (a == 2)
                scoa++;
            if (b == 2)
                scob++;
            if (c == 2)
                scoc++;
        }
        // 0 1 / 0 2 / 1 2
    }
    printf("%d %d %d\n",scoa,scob,scoc);
    return 0;
}