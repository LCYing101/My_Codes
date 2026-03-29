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
ll f1[105], p1[105], f2[105], p2[105];
bool flag[105];
int main()
{
    ll n = read(), m = read(), r = read();
    F(n)
    f1[i] = read();
    F(n)
    p1[i] = read();
    F(n)
    f2[i] = read();
    F(n)
    p2[i] = read();
    F3(i,1,n){
        //f2[j]=f1[i] && !flag[j] 
        ll pos = -1,_min = 0x7f7f7f7f;
        F3(j,1,n){
            if(f2[j] == f1[i] && !flag[j])
            {
                if(p2[j] > p1[i] && p2[j] < _min)
                _min = p2[j] , pos = j;
            }
        }
        if(pos==-1) continue;
        flag[pos] = 1;
    }
    ll cnt = 0;
    F(n) if(!flag[i]) cnt++;
    write(cnt),putchar('\n');
    return 0;
}