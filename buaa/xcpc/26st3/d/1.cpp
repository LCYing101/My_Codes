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

const int maxn = 1e5 + 5;

/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n + 1), c(n + 1), in(n + 1, 0);

    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
        in[a[i]]++;
    }
    for (int i = 1; i <= n; i++)
    {
        cin >> c[i];
    }
    //拓扑排序 + 枚举环
    queue<int> q;
    vector<bool> vis(n + 1);
    for (int i = 1; i <= n; i++)
    {
        if (in[i] == 0)
            q.push(i);
    }

    vector<int> ans;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        ans.push_back(u);
        vis[u] = true;

        int nxt = a[u];
        in[nxt]--;
        if (in[nxt] == 0)
        {
            q.push(nxt);
        }
    }

    for (int i = 1; i <= n; i++)
    {
        if (!vis[i])
        {
            int next = i;
            int min_node = i;
            int min_cost = c[i];
            while (!vis[next])
            {
                vis[next] = true;
                if (c[next] < min_cost)
                {
                    min_cost = c[next],min_node = next;
                }
                next = a[next];
            }
            next = a[min_node];
            while (next != min_node)
            {
                ans.push_back(next);
                next = a[next];
            }
            ans.push_back(min_node);
        }
    }
    for (int i = 0; i < n; i++)
        cout << ans[i] << ' ';
    cout << '\n';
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