#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define Max(a, b) (a > b ? a : b)
#define Min(a, b) (a > b ? b : a)
#define F(n) for (int i = 1; i <= n; i++)
#define J(n) for (int i = n; i >= 1; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
#define maxn (int)5e5 + 5
int n, a[maxn], r_h[maxn], l_h[maxn], r_idx[maxn], l_idx[maxn];
int flag[maxn], MAX;
ll ans;
void deal(int l, int r)
{
    int MIN = Min(a[l], a[r]);
    F3(i, l + 1, r - 1)
    {
        ans += MIN - a[i];
        flag[i] = 1;
    }
}
void init()
{
    scanf("%d", &n);
    F(n)
    {
        scanf("%d", &a[i]);
        MAX = Max(MAX, a[i]);
        l_h[i] = Max(l_h[i - 1], a[i - 1]);
        if (!l_idx[a[i]])
            l_idx[a[i]] = i;
    }
    J(n)
    {
        r_h[i] = Max(r_h[i + 1], a[i + 1]);
        if (!r_idx[a[i]])
            r_idx[a[i]] = i;
    }
    
    // F(n){
        // printf("%d:l_h=%d,r_h=%d\n",i,l_h[i],r_h[i]);
    // }
}
void solve()
{
    // while (!(flag[1] && flag[n]))
        // l_idx[MAX] l_h[l_idx[MAX]]
        int l1 = l_idx[MAX],r1 = r_idx[MAX];
        if(l1!=r1) deal(l1,r1);
        while (l_h[l1] != 0)
        {
            // 结算 idx: l_idx[l_h[l1]] + 1 -> l1 - 1
            //  l1 := l_idx[l_h[l1]]
            int l0 = l_idx[l_h[l1]];
            deal(l0, l1);
            l1 = l0;
        }
        while(r_h[r1]!=0){
            int r0 = r_idx[r_h[r1]];
            deal(r1,r0);
            r1 = r0;
        }
    printf("%lld\n",ans);
}
int main()
{
    init();
    solve();
    return 0;
}