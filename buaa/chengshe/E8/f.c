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
int J[10];
bool used[10], flag;
ll x1, x2, sum;
int _y1, y2, y3;
int _z1,z2,z3;
void solve()
{
    if(J[_y1]==0||J[y2]==0||J[y3]==0) return ;
    if((J[_z1]*J[z2])%10 != J[z3]) return ;
    ll _x1 = 0, _x2 = 0, _sum = 0;
    ll cnt = 1;
    while (x1 / cnt > 0)
    {
        _x1 += J[(x1 / cnt) % 10] * cnt;
        cnt *= 10;
    }
    cnt = 1;
    while (x2 / cnt > 0)
    {
        _x2 += J[(x2 / cnt) % 10] * cnt;
        cnt *= 10;
    }
    cnt = 1;
    while (sum / cnt > 0)
    {
        _sum += J[(sum / cnt) % 10] * cnt;
        cnt *= 10;
    }
    if (_x1 * _x2 == _sum)
    {
        flag = 1;
        printf("%lld * %lld = %lld\n", _x1, _x2, _sum);
    }
}
void dfs(int cnt)
{
    if (cnt == 10)
    {
        solve();
        return;
    }
    for (int i = 0; i <= 9; i++)
    {
        if (flag)
            return;
        if (used[i])
            continue;
        J[cnt] = i, used[i] = 1;
        dfs(cnt + 1);
        used[i] = 0;
    }
}
int main()
{
    scanf("%lld * %lld = %lld", &x1, &x2, &sum);
    _y1 = x1 / 10000, y2 = x2 / 10000;
    _z1 = x1 % 10 , z2 = x2 % 10, z3 = sum % 10;
    ll tmp = sum;
    while (tmp > 0)
        y3 = tmp % 10, tmp /= 10;
    dfs(0);
    return 0;
}