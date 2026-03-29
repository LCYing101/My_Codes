#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define endl putchar('\n')
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
#define MAXN 200005
ll qread()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
int a[MAXN], flag[MAXN];
void solve()
{
    int cnt = 0, tmp;
    while (scanf("%d", &tmp) && ~tmp)
    {
        a[++cnt] = tmp;
    }
    while (scanf("%d", &tmp) && ~tmp)
    {
        F3(i, 1, cnt)
        if (a[i] == tmp)
        {
            flag[i] = 1;
            break;
        }
    }
    F3(i,1,cnt){
        if(flag[i]) continue;
        printf("%d ",a[i]);
    }
    endl;
}
int main()
{
    solve();
    return 0;
}