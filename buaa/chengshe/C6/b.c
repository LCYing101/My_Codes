#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int a[1005],bat[5];
int main()
{
    int t;
    scanf("%d", &t);
    while (t--)
    {
        F3(i,0,2) bat[i] = 0;
        int n;
        scanf("%d", &n);
        F(n)
        {
            scanf("%d", &a[i]);
            a[i] %= 3;
            bat[a[i]]++;
        }
        int flag=1;
        F3(i,0,2){
            int temp = n%2==1?((n+1)>>1):(n>>1);
            if(bat[i]>temp) flag=0;
        }
        if(flag) printf("YES\n");
        else printf("NO\n");
    }
    return 0;
}