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
char m[200005], p[200005], str[200005];
//
void s_print(char s[])
{
    int len = strlen(s);
    F3(i, 0, len - 1)
    putchar(s[i]);
}
char shift(char s)
{
    if (s >= 'a' && s <= 'z')
        return 'A' - 'a' + s;
    else if (s >= 'A' && s <= 'Z')
        return 'a' - 'A' + s;
    else
        return s;
}
void solve()
{
    FILE *fin = fopen("filein.txt", "r");
    FILE *fout = fopen("fileout.txt", "w");
    scanf("%s%s", m, p);
    int m_len = strlen(m);
    while (fgets(str, sizeof(str), fin))
    {
        if (str[0] == '\r')
            continue;
        int sz = strlen(str), ctu;
        F3(i, 0, sz - 1)
        {
            ctu = 0;
            while (ctu <= m_len - 1 && i + ctu <= sz - 1 && (str[i + ctu] == m[ctu] || str[i + ctu] == shift(m[ctu])))
            {
                ctu++;
            }
            if (ctu == m_len)
            {
                fprintf(fout,"%s",p);
                // s_print(p);
                i = i + ctu - 1;
            }
            else
                // putchar(str[i]);
                fprintf(fout,"%c",str[i]);
        }
        // endl;
        fprintf(fout,"\n");
    }
}
int main()
{
    solve();
    return 0;
}