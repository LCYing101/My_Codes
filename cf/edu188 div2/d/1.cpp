#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v) z
#define endl '\n'
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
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
    VVI a(n + 1);
    int t1, t2;
    F(m)
    {
        cin >> t1 >> t2;
        a[t1].emplace_back(t2), a[t2].emplace_back(t1);
    }

    VI color(n + 1, -1);
    int ans = 0;
    F3(i, 1, n)
    {
        if (color[i] != -1)
            continue;
        int cnt[2] = {0, 0};
        bool yeah = 1;
        queue<int> q;

        q.push(i);
        color[i] = 0, cnt[0]++;

        while (!q.empty())
        {
            int u = q.front();
            q.pop();
            for (auto &v : a[u])
            {
                if (color[v] == -1)
                {
                    color[v] = !color[u];
                    cnt[color[v]]++;
                    q.push(v);
                }
                else if (color[u] == color[v])
                {
                    yeah = 0;
                }
            }
        }
        if (yeah)
            ans += max(cnt[0], cnt[1]);
    }
    cout << ans << endl;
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