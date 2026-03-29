#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
#define maxn 200005
int c[maxn], d[maxn];
ll k1[maxn], k2[maxn];
int op[maxn], n, q;
void dfs(int i,int _op){
    if(_op == 1 || _op == 2) return ;
    if(~k1[i] && ~k2[i]) return;
    if(_op == 3){// k1[c[i]]*(k1[d[i]*x+k2[d[i]]]) + k2[c[i]]
        dfs(d[i],op[d[i]]);
        dfs(c[i],op[c[i]]);
        k1[i] = k1[c[i]]*k1[d[i]]%MOD,k2[i] = (k2[c[i]] + k1[c[i]]*k2[d[i]]%MOD)%MOD;
    }
    else if(_op == 4){
        dfs(c[i],op[c[i]]);
        dfs(d[i],op[d[i]]);
        k1[i] = (k1[c[i]] + k1[d[i]])%MOD,k2[i] = (k2[c[i]] + k2[d[i]])%MOD;
    }
}
void init()
{
    memset(k1,-1,sizeof(k1));
    memset(k2,-1,sizeof(k2));
    scanf("%d", &n);
    F(n)
    {
        scanf("%d", &op[i]);
        switch (op[i])
        {
        case 1:
            scanf("%lld", &k2[i]);
            k1[i] = 1;
            break;
        case 2:
            scanf("%lld", &k1[i]);
            k2[i] = 0;
            break;
        case 3:
        case 4:
            scanf("%d%d", &c[i], &d[i]);
            break;
        default:
            break;
        }
    }
    F(n){
        if(op[i] == 3){
            dfs(i,3);
        }
        else if(op[i] == 4){
            dfs(i,4);
        }
    }
}
void solve()
{
    init();
    // F(n){printf("i = %d k1[i] = %lld k2[i] = %lld\n",i,k1[i],k2[i] );}
    scanf("%d", &q);
    ll k, x;
    while (q--)
    {
        scanf("%lld%lld", &k, &x);
        printf("%lld\n", (k1[k] * x % MOD + k2[k]) % MOD);
    }
}
int main()
{
    solve();
    return 0;
}