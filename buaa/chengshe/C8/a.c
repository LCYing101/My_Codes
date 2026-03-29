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
    printf("==================== EXAM HONESTY PLEDGE ====================\n\n");
    printf("I solemnly pledge that:\n");
    printf(" \n");
    printf("1. I will abide by all exam rules and maintain academic integrity");
    printf("2. I will not bring any prohibited materials into the exam room\n");
    printf("3. I will not engage in any form of cheating or communication during the exam\n");
    printf("4. I will not assist others in cheating and will uphold exam fairness\n");
    printf("5. I accept the consequences for any violation of these rules\n\n");
    printf("I understand that honesty is fundamental to character development and \n");
    printf("I commit to taking this exam with complete honesty and integrity.\n");
    printf(" \n");
    printf("=============================================================\n");
    return 0;
}