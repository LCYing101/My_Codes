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
#define rof(i,s,t) for(int i=s;i>=t;i--)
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
    ll a = read(),b = read();
    ll pow_b = (ll)1 << b;
    write(a*pow_b),putchar('\n');
    write(a/pow_b),putchar('\n');
    write((a>>b)%2),putchar('\n');
    // write((ll)1<<20);
    if(a&((ll)1<<b)){
        write((a-((ll)1<<b))),putchar('\n');
    }
    else{
        write(a),putchar('\n');
    }
    write((a|((ll)1<<b))),putchar('\n');
    write((a^((ll)1<<b))),putchar('\n');
    return 0;
}