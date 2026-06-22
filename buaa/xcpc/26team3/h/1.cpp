#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5, INF = 2e18;

/* 定义全局变量 */
void solve()
{
    int n, l, t;
    cin >> n >> l >> t;
    VVP adj(n + 1);
    VI x(n + 1), ans(n + 1);

    int a, b;
    F3(i, 0, l - 1)
    {
        cin >> a >> b;
        adj[b].push_back({a, i});
    }
    F(n) cin >> x[i], ans[i] = x[i];

    for (int bit = 0; bit < 8; bit++)
    {
        priority_queue<P, vector<P>, greater<P>> pq;
        VI dis(n + 1, INF);
        F3(i, 1, n)
        if ((x[i] >> bit) & 1)
            dis[i] = 0, pq.push({0, i});

        while (!pq.empty())
        {
            auto top = pq.top();
            int &cur_d = top.first, &u = top.second;
            pq.pop();

            if (cur_d > dis[u])
                continue;
            for (auto &[v, idx] : adj[u])
            {
                int wait = (idx - (cur_d % l) + l) % l;
                int new_d = cur_d + wait + 1;
                if (new_d < dis[v])
                {
                    dis[v] = new_d;
                    pq.push({new_d, v});
                }
            }
        }

        F3(i, 1, n)
        {
            if (dis[i] <= t)
                ans[i] |= 1 << bit;
        }
    }

    F(n) cout << ans[i] << ' ';
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}