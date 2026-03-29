#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int gcd(int a,int b){
    if(b == 0) return a;
    return gcd(b,a%b);
}
int is_prime(int i){
    int s = sqrt((double)i);
    if(i%2==0)return 0;
    for(int j=3;j<=s;j+=2){
        if(gcd(i,j)!=1) return 0;
    }
    return 1;
}
int main()
{
    int tt;
    scanf("%d",&tt);
    while(tt--){
        int n;
        scanf("%d",&n);
        if(n == 1) n = 2;
        F3(i,n,(int)1e9){
            if(is_prime(i)){
                printf("%d\n",i);
                break;
            }
        }
    }
    return 0;
}