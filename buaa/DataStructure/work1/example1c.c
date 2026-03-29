#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
char s[10000];
int len, ans = 0;
int rd(char *s, int i)
{
    int tmp = 0;
    while (isdigit(s[i]))
    {
        tmp = tmp * 10 + s[i] - '0';
        i++;
    }
    return tmp;
}
void dfs(char *s)
{
    int tmp = 0, i = 0;
    char sgn = '+';
    while (s[i] != '\0')
    {
        if (s[i] >= '0' && s[i] <= '9')
        {
            tmp = tmp * 10 + s[i] - '0';
        }
        else if (s[i] == '+' || s[i] == '-' || s[i] == '=')
        {
            if (sgn == '+')
                ans += tmp;
            else
                ans -= tmp;
            sgn = s[i], tmp = 0;
        }
        else if (s[i] == '*' || s[i] == '/')
        {
            //
            if (s[i] == '*')
                tmp *= rd(s, i + 1);
            else
                tmp /= rd(s, i + 1);
            while (isdigit(s[i + 1]))
                i++;
        }
        i++;
    }

    printf("%d\n", ans);
}
void rm(char *str)
{
    int i = 0, j = 0;

    while (str[i] != '\0')
    {
        if (str[i] != ' ')
        {
            str[j++] = str[i];
        }
        i++;
    }
    str[j] = '\0';
}
void solve()
{
    fgets(s, 10000, stdin);
    rm(s);
    len = strlen(s);
    dfs(s);
}
int main()
{
    solve();
    return 0;
}