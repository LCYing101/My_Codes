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
int read()
{
    int k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
void write(int x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x < 10)
        putchar(x + '0');
    else
        write(x / 10), putchar(x % 10 + '0');
}
bool no_prime[1000005];
void init()
{
    for (int i = 2; i <= 1000000; i++)
    {
        if (no_prime[i])
            continue;
        else
            for (int j = i * 2; j <= 1000000; j += i)
            {
                no_prime[j] = 1;
            }
    }
}
void dfs(int x)
{
    if (!no_prime[x])
    {
        write(x);
        return;
    }
    int t = sqrt(x);
    while (x % t)
        t--;
    dfs(t), putchar('*'), dfs(x / t);
}
int main()
{
    init();
    int n = read();
    while (n--)
    {
        int x = read();
        if (x == 1)
        {
            printf("1\n");
            continue;
        }
        dfs(x);
        putchar('\n');
    }
    return 0;
}