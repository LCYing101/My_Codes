#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
#define maxn (int)5e5+5
int a[maxn];
int main()
{
    int n;
    scanf("%d",&n);
    F(n) scanf("%d",&a[i]);
    int q;
    scanf("%d",&q);
    F(q){
        int x;
        scanf("%d",&x);
        int lans,rans;
        int l=1,r=n;
        while(l<=r){
            int mid = (l+r)>>1;
            if(a[mid]<x) l = mid + 1;
            else r = mid - 1;
        }
        rans = l;
        l=1,r=n;
        while(l<=r){
            int mid = (l+r)>>1;
            if(a[mid]<=x) l = mid + 1;
            else r = mid - 1;
        }
        lans = l;
        printf("%d\n",lans-rans);
    }
    return 0;
}