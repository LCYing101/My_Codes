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
#define MAX_LEN 11000
typedef struct
{
    int d[MAX_LEN]; // 0-based 倒序存储
    int len;        // 数字长度
} BINT;
BINT BINT_change(char str[])
{
    BINT a;
    memset(a.d, 0, sizeof(a.d));
    int pre = 0;
    while (str[pre] == '0')
        pre++; // 前导零
    a.len = strlen(str) - pre;
    if (!a.len)
    {
        a.len = 1, a.d[0] = 0;
        return a;
    }
    for (int i = 0; i < a.len; i++)
    {
        a.d[i] = str[a.len + pre - 1 - i] - '0'; // 逆序存储
    }
    return a;
}
int BINT_cmp(BINT a, BINT b)
{ // 1 a大 0 等大 -1 b大
    if (a.len != b.len)
        return a.len > b.len ? 1 : -1;
    rof(i, a.len - 1, 0) if (a.d[i] != b.d[i]) return a.d[i] > b.d[i] ? 1 : -1;
    return 0;
}
void BINT_print(BINT a)
{
    for (int i = a.len - 1; i >= 0; i--)
        printf("%d", a.d[i]);
    printf("\n");
}
BINT BINT_mul(BINT a, BINT b)
{
    BINT c;
    memset(c.d, 0, sizeof(c.d));
    for (int i = 0; i < a.len; i++)
    {
        for (int j = 0; j < b.len; j++)
        {
            c.d[i + j] += a.d[i] * b.d[j];
        }
    }
    c.len = a.len + b.len; // 含前导零
    for (int i = 0; i < c.len; i++)
    {
        if (c.d[i] >= 10)
        {
            c.d[i + 1] += c.d[i] / 10;
            c.d[i] %= 10;
        }
    }
    while (c.len > 1 && c.d[c.len - 1] == 0)
    {
        c.len--;
    }
    return c;
}
void solve()
{
    char s1[100], s2[100];
    scanf("%s%s", s1, s2);
    BINT n1 = BINT_change(s1), n2 = BINT_change(s2);
    BINT_print(BINT_mul(n1, n2));
}
int main()
{
    solve();
    return 0;
}
