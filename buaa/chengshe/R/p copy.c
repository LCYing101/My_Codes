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
ll xs[1005]; // xs[i] is x^i de xishu
char ch[50];
int main()
{
    ll m = read(), n = read();
    scanf("\n");
    F(m)
    {
        gets(ch);
        ll len = strlen(ch), pos = -1, posx = -1;
        if (ch[len - 1] == '\r')
            ch[len - 1] = '\0', len--;
        for (int i = 0; i < len; i++)
        {
            if (ch[i] == '^')
            {
                pos = i;
            }
            else if (ch[i] == 'x')
                posx = i;
        }

        if (pos == -1) // 一阶的 或者常数
        {
            if (posx == -1 || n >= 2)
                continue;
            // ch[0]~ch[posx-1]
            if (posx == 0)
                xs[0]++;
            else
            {
                ll ret = 0;
                for (int i = 0; i <= posx - 1; i++)
                {
                    ret *= 10;
                    ret += (ll)(ch[i] - '0');
                }
                xs[0] += ret;
            }
        }
        else
        {
            ll a = 0, b = 0;
            if (posx == 0)
                a = 1;
            else
            {
                for (int i = 0; i < posx; i++)
                {
                    a *= 10;
                    a += (ll)(ch[i] - '0');
                }
            }
            for (int i = pos + 1; i < len; i++)
            {
                b *= 10;
                b += (ll)(ch[i] - '0');
            }
            if (b < n)
                continue;
            else
            {
                F(n)
                {
                    a *= b;
                    b--;
                }
                xs[b] += a;
            }
        }
    }
    bool fst = 1,cz=1;
    for (int i = 1000; i >= 0; i--)
    {
        if (xs[i])
        {
            if(i>=1) cz=0;
            if (fst)
                fst = 0;
            else
                putchar('+');

            if (xs[i] == 1)
            {
                if(i>=2)
                printf("x^%d", i);
                else if(i == 1)
                printf("x");
                else printf("1");
            }
            else
            {
                if (i >= 2)
                    printf("%lldx^%d", xs[i], i);
                else if (i == 1)
                    printf("%lldx", xs[1]);
                else
                    printf("%lld", xs[0]);
            }
        }
    }
    if(cz&&!xs[0]) printf("0");
    // if(xs[1]){

    // }
    // if (xs[0])
    //     printf("+%lld", xs[0]);
    putchar('\n');
    return 0;
}