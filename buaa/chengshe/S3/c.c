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
char ch[500];
bool flag[500];
bool check(int i, int j)
{
    if (ch[i] >= 'a' && ch[i] <= 'z' && ch[j] >= 'a' && ch[j] <= 'z' && ch[i] < ch[j])
        return 1;
    if (ch[i] >= '0' && ch[i] <= '9' && ch[j] >= '0' && ch[j] <= '9' && ch[i] < ch[j])
        return 1;
    return 0;
}
int p1, p2, p3;
void deal(int s)
{
    //(ch[s-1]~ch[s+1])
    int cnt = 0;
    char tmp[2000];
    F3(i, ch[s - 1] + 1, ch[s + 1] - 1)
    {
        F3(j, 1, p2)
        {
            if (p1 == 1)
                tmp[cnt++] = i;
            else if (p1 == 3)
                tmp[cnt++] = '*';
            else
            {
                if (i >= 'a' && i <= 'z')
                    tmp[cnt++] = i - 32;
                else
                    tmp[cnt++] = i;
            }
        }
    }
    if (p3 == 1)
    {
        F3(i, 0, cnt - 1)
        putchar(tmp[i]);
    }
    else
    {
        rof(i, cnt - 1, 0) putchar(tmp[i]);
    }
}
int main()
{
    scanf("%d %d %d\n", &p1, &p2, &p3);
    scanf("%s", ch);
    int len = strlen(ch);
    F3(i, 1, len - 2)
    {
        if (ch[i] == '-')
        {
            if (check(i - 1, i + 1))
                flag[i - 1] = 1;
        }
    }
    // p1 1小写 2 大写 3 *
    // p2 重复数
    // p3 1原序 2逆序
    F3(i, 0, len - 1)
    {
        if (!flag[i])
            putchar(ch[i]);
        else
        {
            putchar(ch[i]);
            deal(i + 1);
            // putchar(ch[i+2]);
            i++;
        }
    }
    putchar('\n');
    return 0;
}