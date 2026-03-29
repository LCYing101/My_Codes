#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int f1(int x) {
    return -~x++;
}
int f2(int x) {
    return ~-x++;
}
int main()
{
    int x;
    while(scanf("%d",&x)!=EOF){
        printf("%d %d\n",f1(x),f2(x));
    }
    return 0;
}