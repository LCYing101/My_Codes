#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int n, q;
unsigned int f[(int)1.4e7 + 5];
int main()
{
    scanf("%d%u%d", &n, &f[0], &q);
    int i;
    for (i = 1; i <= n; i++)
    {
        unsigned int x = f[i - 1];
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        f[i] = x;
    }
    while(q--){
        scanf("%d",&i);
        printf("%u\n",f[i]);
    }
    return 0;
}