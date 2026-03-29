#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
/* 定义全局变量 */
ll pow(ll a, ll n,ll _mod)
{ // 快速幂 __int128 is allowed!
    ll base = a;
    ll ret = 1;
    for (; n; n = n >> 1)
    {
        if (n & 1)                   // 取最低位
            ret = ret * base % _mod; // 是1就乘
        base = base * base % _mod;   // base增增
    }
    return ret;
}
void solve()
{
    ll a,b,p;
    cin >> a >> b >> p;
    // cout << pow(a,b,p) << endl;
    printf("%lld^%lld mod %lld=%lld\n",a,b,p,pow(a,b,p));
}

signed main(int argc, char **argv)
{
    // ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}