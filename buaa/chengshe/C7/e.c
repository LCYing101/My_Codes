#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll read()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f; // 别忘记标记的负数要乘进去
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
int n, flag[2005], CAPS[2005];
char ch[5050], dic[50][100];
int main()
{
    fgets(ch, 5000, stdin);
    int size = strlen(ch);
    for (int j = 0; j < size; j++)
    {
        if (ch[j] >= 'A' && ch[j] <= 'Z')
            ch[j] += 'a' - 'A', CAPS[j] = 1;
        if (ch[j] == '\n' || ch[j] == '\r')
        {
            size = j;
            ch[j] = '\0';
            break;
        }
    }
    ///
    n = read();
    F(n)
    scanf("%s", dic[i]);
    // printf("%s",dic[1]);
    F3(i, 1, n)
    {
        int len = strlen(dic[i]);
        for (int j = 0; j < len; j++)
        {
            if (dic[i][j] == '\n' || dic[i][j] == '\r')
            {
                len = j;
                dic[i][j] = '\0';
                break;
            }
        }

        F3(k, 0, size - len + 1)
        { // k ~ k+len-1
            if (ch[k + len - 1] != dic[i][len - 1])
                continue;
            int ii = 1;
            while ((ch[k + ii - 1] == dic[i][ii - 1]) && ii < len)
                ii++;
            if (ii == len)
                F3(l, 1, len)
            flag[k + l - 1] = 1;
        }
    }
    F3(i, 0, size - 1)
    {
        if (flag[i])
            putchar('*');
        else
        {
            ch[i]+=(int)('A'-'a')*CAPS[i];
            putchar(ch[i]);
        }
    }
    putchar('\n');
    return 0;
}