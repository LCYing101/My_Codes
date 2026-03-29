#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9

typedef long long ll;
map<ll, vector<int>> cache;
vector<int> ask(ll k)
{
    if (k <= 0)
        return {};
    if (cache.count(k))
        return cache[k];
    cout << "? " << k << endl
         << flush;
    int q;
    cin >> q;
    if (q == -1)
        exit(0);
    if (q == 0)
        return cache[k] = {};
    vector<int> path(q);
    for (int i = 0; i < q; ++i)
        cin >> path[i];
    return cache[k] = path;
}

void solve()
{
    int n;
    cin >> n;
    cache.clear();
    vector<pair<int, int>> edges;

    // 找到每个顶点作为起点的起始 k 值
    vector<ll> start_pos(n + 2);
    ll max_k = 1LL << 30;

    for (int i = 1; i <= n; ++i)
    {
        ll l = 1, r = max_k, mid, ans = max_k + 1;
        while (l <= r)
        {
            mid = l + (r - l) / 2;
            vector<int> p = ask(mid);
            if (p.empty() || p[0] >= i)
                ans = mid,
                r = mid - 1;
            else
                l = mid + 1;
        }
        start_pos[i] = ans;
    }
    start_pos[n + 1] = max_k + 1; // 边界

    // 探测每个顶点的出边
    for (int u = 1; u <= n; ++u)
    {
        ll current_k = start_pos[u] + 1; // 跳过路径 (u) 本身

        while (current_k < start_pos[u + 1])
        {
            vector<int> p = ask(current_k);
            if (p.empty() || p[0] != u)
                break; // 越界或到下一个起点了

            if (p.size() >= 2)
            {
                int v = p[1];
                edges.push_back({u, v});

                // 二分查找下一个邻居：找到最后一个以 (u, v) 为前缀的位置
                ll l = current_k, r = start_pos[u + 1] - 1, last_k = current_k;
                while (l <= r)
                {
                    ll mid = l + (r - l) / 2;
                    vector<int> p_mid = ask(mid);
                    if (!p_mid.empty() && p_mid.size() >= 2 && p_mid[0] == u && p_mid[1] == v)
                    {
                        last_k = mid,
                        l = mid + 1;
                    }
                    else
                    {
                        r = mid - 1;
                    }
                }
                current_k = last_k + 1; // 跳到下一个邻居
            }
            else
                current_k++;
        }
    }
    cout << "! " << edges.size() << endl;
    for (auto &e : edges)
    {
        cout << e.first << " " << e.second << endl;
    }
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}