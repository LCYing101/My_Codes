#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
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
char word[50], mima[30];
char str[200005];
bool used[30]; // 0-based
int cnt = 0;
//
void solve()
{
    scanf("%s", word);
    int len_w = strlen(word);
    F3(i, 0, len_w - 1)
    {
        if (word[i] > 'z' || word[i] < 'a' || used[word[i] - 'a'])
            continue;
        used[word[i] - 'a'] = 1;
        mima[cnt++] = word[i];
    }
    rof(i, 25, 0)
    {
        //'a'+25
        if (!used[i])
            mima[cnt++] = 'a' + i;
    }

    FILE *fin = fopen("encrypt.txt", "r");
    FILE *fout = fopen("output.txt", "w");
    while (fgets(str, sizeof(str), fin))
    {
        int sz = strlen(str);
        F3(i, 0, sz - 1)
        {
            if (str[i] >= 'a' && str[i] <= 'z')
            {
                // fprintf(fout,"%c",mima[str[i]-'a']);
                fputc(mima[str[i] - 'a'], fout);
            }
            else
                fputc(str[i], fout);
        }
        fputc('\n', fout);
    }
}
int main()
{
    solve();
    return 0;
}