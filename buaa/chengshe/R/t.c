#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-10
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
double a[10];
bool f_ans; // 存在该下标
char ch[5];
int ans1[5], ans2[5];
ll _round(double a)
{
    ll t1 = a + eps, t2 = a;
    if (fabs(t1 - a) <= eps)
        return t1;
    if (fabs(t2 - a) <= eps)
        return t2;
    return -1;
}
void dfs(int cnt, int f[])
{ // cnt=3 calc a[5] ; cnt=2 calc a[6] ; cnt=1 calc a[7] ;
    // bound
    if (f_ans)
        return;
    if (!cnt)
    {
        ll tmp = _round(a[7]);
        if (fabs((double)tmp - a[7]) <= eps && tmp % 24 == 0 && !f_ans)
        {
            f_ans = 1;
            printf("YE5\n");
            rof(i, 3, 1)
                printf("%c %d %d\n", ch[i], ans1[i], ans2[i]);
        }
        return ;
    }
    // 搜索
    int flag[10];
    F3(i, 1, 6)
    flag[i] = f[i];
    if (cnt != 3)
        flag[ans1[cnt + 1]] = flag[ans2[cnt + 1]] = false, flag[7 - cnt] = true;
    F3(i, 1, 5)
    if (flag[i])
    F3(j, i + 1, 6)
    if (flag[j] && !f_ans)
    {
        ans1[cnt] = i, ans2[cnt] = j;
        ch[cnt] = '+', a[8 - cnt] = a[i] + a[j], dfs(cnt - 1, flag);
        ch[cnt] = '*', a[8 - cnt] = a[i] * a[j], dfs(cnt - 1, flag);
        ch[cnt] = '-', a[8 - cnt] = a[i] - a[j], dfs(cnt - 1, flag);
        ch[cnt] = '/', a[8 - cnt] = a[i] / a[j], dfs(cnt - 1, flag);
        ans1[cnt] = j, ans2[cnt] = i;
        ch[cnt] = '-', a[8 - cnt] = a[j] - a[i], dfs(cnt - 1, flag);
        ch[cnt] = '/', a[8 - cnt] = a[j] / a[i], dfs(cnt - 1, flag);
    }
}
void init()
{
    f_ans = 0;
    // F3(i, 1, 7)
    // flag[i] = false;
    F(4)
    a[i] = read();
}
void solve()
{
    init();
    int f[10];
    memset(f,0,sizeof(f));
    f[1] = f[2] = f[3] = f[4] = 1;
    dfs(3, f);
    if (!f_ans)
        printf("N0\n");
}
int main()
{
    int tt = read();
    while (tt--)
        solve();
    return 0;
}