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
char str[10000];
bool check(char i, char j)
{
    if (i < j && (i >= '0' && j <= '9') || (i >= 'a' && j <= 'z') || (i >= 'A' && j <= 'Z'))
        return true;
    return false;
}
int main()
{
    scanf("%s", str);
    int len = strlen(str);
    F3(i, 0, len - 1)
    {
        if (str[i] != '-' || i == 0 || i == len - 1)
        {
            putchar(str[i]);
        }
        else
        {
            if (check(str[i - 1], str[i + 1]))
            {
                F3(j, str[i - 1] + 1, str[i + 1] - 1)
                putchar(j);
            }
            else putchar('-');
        }
    }
    putchar('\n');
    return 0;
}