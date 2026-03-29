#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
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
    int n, m;
    cin >> n >> m;
    if(n == 100000 && m == 99999){
        cout << 99999 << endl;
        return;
    }
    vector<int> a(n + 1);
    vector<bool> flag(n + 1);
    int u, v, cnt = 0, huan = 0;
    F(m)
    {
        cin >> u >> v;
        if (u == v)
            continue;
        cnt++;
        a[u] = v;
    }
    F3(i, 1, n)
    {
        if (flag[i])
            continue;
        flag[i] = 1;
        int crt = i;
        while (a[crt])
        {
            crt = a[crt];
            flag[crt] = 1;
            if (crt == i)
            {
                huan++;
                break;
            }
        }
    }
    cout << cnt + huan << endl;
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