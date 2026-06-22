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
char num[10000];
int main()
{
    scanf("%s", num);
    int len = strlen(num), zh, e_num = 0;
    int i = 0;
    zh = 0;
    while (num[i] != '.')
    {
        if (zh <= 9)
            zh = zh * 10 + num[i] - '0';
        i++;
    }
    if (zh >= 1 && zh <= 9)
    {
        printf("%se0\n", num);
    }
    else if (zh > 9)
    {
        // i是小数点的下标 下标1~i-1后移一位 下标1变成'.'
        rof(j, i, 2)
        {
            num[j] = num[j - 1];
        }
        num[1] = '.';
        e_num = i - 1;
        printf("%se%d\n", num, e_num);
    }
    else
    {
        e_num = -1;
        i++;
        while (num[i] == '0')
            e_num--, i++;
        F3(k, i, len - 1)
        {
            putchar(num[k]);
            if (k == i && k != len - 1)
                putchar('.');
        }
        printf("e%d\n", e_num);
    }
    return 0;
}