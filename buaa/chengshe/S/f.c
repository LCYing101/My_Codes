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
char ch[100005], ha[50];
const char dy[] = "0ETAOINSHRDLCUMWFGYPBVKJXQZ";
ll f[40]; // 1 ~ a
int main()
{
    int cnt = 0;
    while (scanf("%c",&ch[cnt]) != EOF)
    {
        // F(26) f[i] = 0;
        // int len = strlen(ch);
        // 0~len-1
        if (ch[cnt] >= 'a' && ch[cnt] <= 'z')
            f[(int)(ch[cnt] - 'a' + 1)]++;
        else if (ch[cnt] >= 'A' && ch[cnt] <= 'Z')
            f[(int)(ch[cnt] - 'A' + 1)]++;
        cnt++;
    }
    F3(i, 1, 26)
    {
        int _max = 0, pos = 0;
        F3(j, 1, 26)
        {
            if (f[j] > _max)
                _max = f[j], pos = j;
        }
        ha[pos] = dy[i], f[pos] = -1;
    }

    for (int i = 0; i < cnt; i++)
    {
        if (ch[i] >= 'A' && ch[i] <= 'Z')
            putchar(ha[(int)(ch[i] - 'A' + 1)]);
        else if (ch[i] >= 'a' && ch[i] <= 'z')
            putchar(ha[(int)(ch[i] - 'a' + 1)] + 32);
        else
            putchar(ch[i]);
    }
    putchar('\n');
    return 0;
}