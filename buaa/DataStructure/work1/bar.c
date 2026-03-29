#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) (((l) + (r)) >> 1)
#define max(a, b) (a) > (b) ? (a) : (b)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
int freq[30], _max = 0;
int main()
{
    char ch;
    while (scanf("%c", &ch) != EOF)
    {
        if (ch >= 'a' && ch <= 'z')
        {
            freq[ch - 'a' + 1]++;
            _max = max(_max, freq[ch - 'a' + 1]);
        }
    }
    rof(line, _max, 1)
    {
        F3(i, 1, 26)
        {
            if (freq[i] >= line)
                putchar('*');
            else
                putchar(' ');
        }
        putchar('\n');
    }
    F3(i, 0, 25)
    putchar('a' + i);
    putchar('\n');
    return 0;
}