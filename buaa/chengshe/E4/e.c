#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define dF3(i, s, t) for (int i = s; i >= t; i--)
typedef long long ll;
int h[105];
int main()
{
    int n,x,y;
    scanf("%d",&n);
    F3(i,0,n-1) scanf("%d",&h[i]);
    scanf("%d%d",&x,&y);
    dF3(i,20,0){
        F3(j,0,n-1){//(j,i)
            if(i>=0&&i<h[j]) printf("*");
            else if(i == h[j]) printf("_");
            else if((j == x-1 || j == x+1)&& i == y) printf("-");
            else if(j == x && i == y) printf("o");
            else printf(".");
        }
        printf("\n");
    }
    return 0;
}