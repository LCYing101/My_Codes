#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;

int main()
{
    int n;
    scanf("%d",&n);
    for(int i=0;i<=n;i++){
        int t=i;
        int cnt=0;
        while(t!=0){
            t=t&(t-1);
            cnt++;
        }
        printf("%d ",cnt);
    }
    printf("\n");
    return 0;
}