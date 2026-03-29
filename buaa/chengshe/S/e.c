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
typedef struct
{
    int x, sum;
} data;
data d[500005];
int n;
int deal(ll x)
{
    if (x == 0)
        return 0;
    ll ans = 0;
    if (x < 0)
    {
        ans += 32;
        // printf("1<<31=%lld\n",(ll)1<<31);
        x = ((ll)1<<31) +x;
    }
    int i = 0;
    while(x > 0){
        if(x&1) ans += (i+1);
        i++;
        x>>=1;
    }
    return ans;
}
int cmp(const void *a,const void *b){
    data *da = (data *)a,*db = (data *)b;
    if(da->sum != db->sum)
    return da->sum > db->sum ? -1 : 1;
    else return da->x > db->x ? -1 : 1;
}
int main()
{
    n = read();
    F(n)
    {
        d[i].x = read();
        d[i].sum = deal(d[i].x);
        // printf("x=%d sum=%d\n",d[i].x,d[i].sum);
    }
    qsort(d+1,n,sizeof(data),cmp);
    F(n){
        printf("%d\n",d[i].x);
    }
    return 0;
}