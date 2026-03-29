#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
#define maxn (int)1e6 + 5
char ch[maxn];
ll t[] = {0, 1, 2, 3, 4, 4, 5, 6, 7, 8};
ll f[maxn];
ll trans(char a)
{
    return t[(int)(a - '0')];
}
int main()
{
    ll cnt = 0;
    char t;
    while (scanf("%c", &t) != EOF && t >= '0' && t <= '9')
        ch[++cnt] = t;
    f[1] = 9, f[0] = 1;
    F3(i, 2, (int)1e6)
    {
        f[i] = f[i - 1] * 9;
        f[i] %= MOD;
    }
    ll ans = 0;
    F3(i, 1, cnt)
    {
        ans += trans(ch[i]) * f[cnt - i] % MOD;
        ans %= MOD;
        if (ch[i] == '5')
        {
            ans += f[cnt - i] - 1;
            ans %= MOD;
            break;
        }
    }
    printf("%lld\n", (ans + 1)%MOD);
    return 0;
}