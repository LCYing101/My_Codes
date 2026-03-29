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
ll px[100005], py[100005], qx[100005], qy[100005], sumx0, sumx1, sumy0, sumy1;
int main()
{
    int n = read(), s = read();
    F(n)
    {
        px[i] = read(),
        py[i] = read(), qx[i] = read(), qy[i] = read();
        sumx0 += px[i], sumx1 += qx[i], sumy0 += py[i], sumy1 += qy[i];
    }
    ll dx = (sumx1-sumx0+(ll)2*px[s])/(ll)2,dy = (sumy1-sumy0+(ll)2*py[s])/(ll)2;
    F3(i,1,n){
        if(dx==px[i] && dy == py[i]){
            printf("%d\n",i);
            return 0;
        }
    }
    return 0;
}