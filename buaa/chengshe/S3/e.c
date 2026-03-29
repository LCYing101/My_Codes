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
    int sco, cns, id;
} stu;
stu s[305];
int _cmp(const void *b,const void *a){
    stu *sa = (stu *)a,*sb = (stu *)b;
    if(sa->sco!=sb->sco) return sa->sco > sb->sco ? 1 : -1;
    if(sa->cns!=sb->cns) return sa->cns > sb->cns ? 1 : -1;
    return sa->id < sb -> id ? 1 : -1;
}
int main()
{
    int n = read();
    F(n)
    {
        int x1 = read(), x2 = read(), x3 = read();
        s[i].sco = x1 + x2 + x3, s[i].cns = x1, s[i].id = i;
    }
    qsort(s+1,n,sizeof(stu),_cmp);
    F3(i,1,5) printf("%d %d\n",s[i].id,s[i].sco);
    return 0;
}