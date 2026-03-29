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
int _pow(int a,int cnt){
    int ans = 1;
    F(cnt) ans*=a;
    return ans;
}
void solve()
{
    char t = getchar();
    while (t != 'x')
        t = getchar();
    int tmp;
    int f, cnt;
    while (t != '\n' &&t!=-1)
    {
        if (t >= '0' && t <= '9')
            tmp = t - '0';
        else if (t >= 'a' && t <= 'f')
            tmp = t - 'a' + 10;
        else{
            t = getchar();
            continue;
        }
        f = 0,cnt = 0;
        while (tmp > 0)
        {
            if (tmp % 2)
                f += _pow(10,cnt);
            cnt++;
            tmp >>= 1;
        }
        printf("%04d ", f);
        t = getchar();
    }
    putchar('\n');
}
int main()
{
    int n = read();
    char ch[6];
    while (n--)
    {
        solve();
        // ull ans = 0;
        // ull base = (ull)1 << 60;
        // scanf("0x%s", ch);
        // for (int i = 0; i < 4; i++)
        // {
        //     if (ch[i] >= '0' && ch[i] <= '9')
        //         ans += base * (ull)(ch[i] - '0');
        //     else
        //         ans += base * (ull)(ch[i] - 'a' + 11);
        //     base >>= 4;
        // }
        // scanf("%s", ch);
        // for (int i = 0; i < 4; i++)
        // {
        //     if (ch[i] >= '0' && ch[i] <= '9')
        //         ans += base * (ull)(ch[i] - '0');
        //     else
        //         ans += base * (ull)(ch[i] - 'a' + 11);
        //     base >>= 4;
        // }
        // scanf("%s", ch);
        // for (int i = 0; i < 4; i++)
        // {
        //     if (ch[i] >= '0' && ch[i] <= '9')
        //         ans += base * (ull)(ch[i] - '0');
        //     else
        //         ans += base * (ull)(ch[i] - 'a' + 11);
        //     base >>= 4;
        // }
        // scanf("%s", ch);
        // for (int i = 0; i < 4; i++)
        // {
        //     if (ch[i] >= '0' && ch[i] <= '9')
        //         ans += base * (ull)(ch[i] - '0');
        //     else
        //         ans += base * (ull)(ch[i] - 'a' + 11);
        //     base >>= 4;
        // }
        // printf("%llu\n",ans);
    }
    return 0;
}