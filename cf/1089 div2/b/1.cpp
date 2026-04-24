#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll,ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u,v) make_pair(u,v)
#define endl '\n'
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) ((l + r) >> 1)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////
    
const int maxn = 2e5 + 5;

/* 定义全局变量 */
void solve()
{
    //奇数最多坐(n+1)/2个，偶数最多坐n/2个
    //[(n+1)/2+1,n]总是对答案不影响的，全部都选
    //在遍历的过程中记录到达该地需要不选的个数 线性计算
    int n;
    cin >> n;
    VI p(n+1),pos(n+1,0);
    F(n) cin >> p[i];
    int cnt = 0,ans = -1;
    F3(i,1,n){
        cnt += 1-pos[i];
        ans = max(ans,cnt);
        pos[p[i]]++;
    }
    cout << cnt << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}

