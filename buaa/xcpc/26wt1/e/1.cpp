#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 1000000007
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;
bool vis[maxn];
int jc[maxn];
/* 定义全局变量 */
void solve()
{
    int n, m;
    cin >> n >> m;
    F(n)
    vis[i] = 0;
    vector<vector<int>> a(n + 1);
    int u, v;
    F(m)
    {
        cin >> u >> v;
        a[u].emplace_back(v), a[v].emplace_back(u);
    }
    int ans = 2;
    queue<P> q;
    if(n == 2){
        cout << 2 << endl;
        return;
    }
    int start = 1;
    while(a[start].size()<2) start++;
    q.push({start, 0});
    while (!q.empty())
    {
        int h = q.front().first, fa = q.front().second;
        q.pop();
        vis[h] = 1;
        int cnt = 0, cnt_nl = 0;
        for (auto i : a[h])
        {
            if (i == fa)
                continue;
            if (vis[i])
            {
                cout << 0 << endl;
                return;
            }
            if (a[i].size() > 1)
                cnt_nl++;
            cnt++;
            q.push({i, h});
        }
        if (cnt_nl >= 3 || (cnt_nl == 2 && fa != 0))
        {
            cout << 0 << endl;
            return;
        }
        if (fa == 0)
        {
            if (cnt_nl == 2)
            {
                ans = (ans * 2 % MOD) * jc[cnt - 2] % MOD;
            }
            else if (cnt_nl == 1)
            {
                ans = (ans * 2 % MOD) * jc[cnt - 1] % MOD;
            }
            else
                ans = ans * jc[cnt] % MOD;
        }
        else
        {
            if (cnt_nl)
            {
                ans = (ans * jc[cnt - 1] % MOD);
            }
            else
                ans = ans * jc[cnt] % MOD;
        }
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    jc[0] = 1;
    F(maxn - 5)
    {
        jc[i] = jc[i - 1] * i % MOD;
    }
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}