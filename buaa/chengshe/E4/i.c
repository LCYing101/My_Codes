#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define max(a, b) a > b ? a : b
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int n, a[5005],f[5005];
int cmpfunc(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}
void init()
{
    scanf("%d", &n);
    F(n){
    scanf("%d", &a[i]);
    f[i] = 1;
    }
}
void solve()
{
    init();
    F3(i,1,n){
        F3(j,1,i-1){
            if(a[i]>=a[j]) f[i] = max(f[i],f[j]+1);
        }
        // printf("f[%d]=%d\n",i,f[i]);
    }
    int ans=0;
    F(n) ans=max(ans,f[i]);
    printf("%d\n",n-ans);
}
int main()
{
    solve();
    return 0;
}