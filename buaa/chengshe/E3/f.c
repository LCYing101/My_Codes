#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
#define maxn 100005
int n,a[maxn],t;
int main()
{
    scanf("%d",&n);
    F(n){
        scanf("%d",&t);
        a[t]++;
    }
    F3(i,1,10000){
        if(a[i] == 0) continue;
        printf("%d : %d\n",i,a[i]);
    }
    return 0;
}