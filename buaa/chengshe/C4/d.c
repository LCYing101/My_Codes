#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;

int main()
{
    F3(i,100,999){
        int n1,n2,n3,temp=i;
        n1=temp%10,temp/=10;
        n2=temp%10,temp/=10;
        n3=temp%10,temp/=10;
        n1=n1*n1*n1,n2=n2*n2*n2,n3=n3*n3*n3;
        if(i%(n1+n2+n3) == 0 ) printf("%d\n",i);
    }
    return 0;
}