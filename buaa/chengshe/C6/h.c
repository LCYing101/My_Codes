#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int flag[55];
int n, k;
void output()
{
    F(n)
    if (flag) printf("(");
    else printf(")");
    printf("\n");
}
void dfs(int i, int l_num)
{
    if (i == n)
    {
        output();
        return;
    }
    if(l_num<i-l_num) return;
    if(l_num<n) dfs(i+1,l_num+1);
    dfs(i+1,l_num);
}
int main()
{
    scanf("%d%d", &n, &k);
    dfs(1, 0);
    return 0;
}