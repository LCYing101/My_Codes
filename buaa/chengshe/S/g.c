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
int h, w, k;
char map[100][100];
void solve()
{
    h = read(), w = read(), k = read();
    F3(i, 0, h - 1)
    scanf("%s", map[i]); // map[0~h-1][0~w-1]
    ll ans = 0x7f7f7f7f;
    bool flag = 0;
    F3(i, 0, h- k)
    {
        F3(j, 0, w - k)
        {

            int cnt = 0;
            F3(tx, i, i + k - 1)
            {
                F3(ty, j, j + k - 1)
                {
                    if (map[tx][ty] == 'x')
                    {
                        flag = 1;
                        break;
                    }
                    else if (map[tx][ty] == '.')
                        cnt++;
                }
                if (flag)
                    break;
            }
            if (flag)
            {
                flag = 0;
                continue;
            }
            else
            {
                if (cnt < ans)
                    ans = cnt;
            }

        }
    }
    if(ans == 0x7f7f7f7f) printf("-1\n");
    else printf("%lld\n",ans);
}
int main()
{
    int t = read();
    while (t--)
    {
        solve();
    }
    return 0;
}