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
char ch[10000];
int dy[10000];
int sta[10000], cnt = 0;
void dfs(int l, int r)
{
    // l ~ r 输出once
    F3(i, l, r)
    {
        if ((ch[i] >= 'a' && ch[i] <= 'z') || (ch[i] >='A' && ch[i] <='Z'))
            putchar(ch[i]);
        else
        {
            int num;
            if (i + 1 <= r && ch[i + 1] >= '0' && ch[i + 1] <= '9')
                num = 10 + ch[i + 1] - '0', i++;
            else
                num = ch[i] - '0';
            // i+1是右括号
            // ch[i+2] ~ ch[dy[i+1]-1]
            while (num--)
                dfs(i + 2, dy[i + 1] - 1);
            i = dy[i + 1];//注意自增
        }
    }
}
void solve()
{
    cnt = 0;
    scanf("%s", ch);
    int len = strlen(ch);
    F3(i, 0, len - 1)
    {
        if (ch[i] == '(')
            sta[++cnt] = i;
        if (ch[i] == ')')
            dy[sta[cnt--]] = i;
    }
    // F3(i,0,len-1) printf("dy[%d]=%d\n",i,dy[i]);
    dfs(0,len-1);
}
int main()
{
    int n = read();
    while (n--)
    {
        solve();
        putchar('\n');
    }
    return 0;
}