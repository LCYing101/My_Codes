#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
#define maxn (int)1e6 + 5
int n, m, a[maxn], b[maxn];
int main()
{
    scanf("%d%d", &m, &n);
    F(m)
    scanf("%d", &a[i]);
    F(n)
    scanf("%d", &b[i]);
    int d1 = 1, d2 = 1;
    while (d1 <= m || d2 <= n)
    {
        if(d1>m){
            F3(i,d2,n) printf("%d ",b[i]);
            break;
        }
        if(d2>n){
            F3(i,d1,m) printf("%d ",a[i]);
            break;
        }
        if(a[d1]>b[d2]) printf("%d ",b[d2++]);
        else printf("%d ",a[d1++]);
    }
    printf("\n");
    return 0;
}