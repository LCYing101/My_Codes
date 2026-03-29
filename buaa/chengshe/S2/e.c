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
char ch[20][50000];
int main()
{
    int n = read(), q = read();
    F(n)
    scanf("%s", ch[i]);
    // printf("%d",strlen(ch[1]));
    while (q--)
    {
        int op, x, y, i;
        op = read();
        if (op == 2)
        {
            y = read();
            printf("%s\n", ch[y]);
            continue;
        }
        else
        {
            x = read(), y = read(), i = read();
        }
        char tmp[50000];
        // op=read(),x=read(),y=read(),i=read();
        ll lenx = strlen(ch[x]), leny = strlen(ch[y]);
        ll cnt = 0;
        F3(j, 0, i - 1)
        tmp[cnt++] = ch[y][j];
        F3(j, 0, lenx - 1)
        tmp[cnt++] = ch[x][j];
        F3(j, i, leny - 1)
        tmp[cnt++] = ch[y][j];
        tmp[cnt] = '\0';
        F3(j, 0, cnt)
        ch[y][j] = tmp[j];
    }
    return 0;
}