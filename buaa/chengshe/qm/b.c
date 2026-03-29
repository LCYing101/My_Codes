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
int main()
{
    char s1[20], s2[20];
    while (scanf("%s %s", s1, s2) != EOF)
    {
        int flag = -1;//1小
        int len1 = strlen(s1),len2=strlen(s2);
        int s;
        if(len1 < len2) s = len1;
        else s = len2;
        F3(i,0,s){
            if(s1[i] < s2[i]) {
                flag = 1;
                break;
            }
            else if(s1[i] > s2[i]){
                flag = 0;
                break;
            }
        }
        if(flag == -1)
        flag = len1 > len2 ? 1 : 0;
        if (strlen(s1) == strlen(s2))
            if (flag)
                puts(s1);
            else
                puts(s2);
        else
        if (flag)
                puts(s2);
            else
                puts(s1);
    }
    return 0;
}