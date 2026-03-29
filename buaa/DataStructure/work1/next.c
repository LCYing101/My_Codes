#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
bool flag[15];
int n, pos[15];
void dfs(int s)
{
    if (s == n+1)
    {
        F3(j, 1, n)
        printf("%d ", pos[j]);
        putchar('\n');
    }
    F3(i,1,n){
        if(flag[i]) continue;
        flag[i] = 1,pos[s] = i;
        dfs(s+1);
        flag[i] = 0;
    }
}
int main()
{
    scanf("%d", &n);
    dfs(1);
    return 0;
}