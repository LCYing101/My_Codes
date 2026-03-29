#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
void hd(int n)
{
    if (n == 1)
    {
        printf("1");
        return;
    }
    if (n % 2)
    {
        if(n/2 == 1){
            printf("1+1+1");
            return;
        }
        printf("(");
        hd(n / 2);
        printf(")+1+(");
        hd(n / 2);
        printf(")");
    }
    else
    {
        if(n/2 == 1){
            printf("1+1");
            return ;
        }
        printf("(");
        hd(n / 2);
        printf(")+(");
        hd(n / 2);
        printf(")");
    }
}
void solve()
{
    int n;
    scanf("%d", &n);
    if(n == 1) {printf("1\n");return;}
    printf("(");
    hd(n);
    printf(")");
    printf("\n");
}
int main()
{
    int tt;
    scanf("%d", &tt);
    while (tt--)
    {
        solve();
    }
    return 0;
}