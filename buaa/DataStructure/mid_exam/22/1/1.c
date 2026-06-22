#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define endl putchar('\n')
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll qread()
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
// 定义全局变量

//
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
bool alpha[30]; // 1-based
char key[50];
int cnt = 0;
void solve()
{
    char s[100];
    fgets(s, 50, stdin);
    int len = strlen(s);
    F3(i, 0, len - 1)
    {
        if (isalpha(s[i]))
        {
            if (alpha[s[i] - 'a' + 1])
                continue;
            s[i] = tolower(s[i]);
            key[++cnt] = s[i], alpha[s[i] - 'a' + 1] = 1;
        }
    }
    F3(i, 1, cnt / 2)
    {
        // i ~ cnt-i
        char tmp = key[i];
        key[i] = key[cnt - i + 1];
        key[cnt - i + 1] = tmp;
    }
    rof(i, 26, 1)
    {
        if (alpha[i])
            continue;
        key[++cnt] = 'a' + i - 1;
    }
    F3(i, 1, 26)
    putchar('a' + i - 1);
    endl;
    F3(i, 1, 26)
    putchar(key[i]);
    endl;
}
int main()
{
    solve();
    return 0;
}