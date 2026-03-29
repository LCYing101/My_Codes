#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 5e5 + 5;
/* 定义全局变量 */
int fa[maxn], deg[maxn], n, m;
bool s[maxn];
int find(int x) { return fa[x] == x ? x : fa[x] = x; }
void solve()
{
    cin >> n >> m;
    F(n)
    fa[i] = i;
    vector<vector<P>> a(n + 1);
    int u, v, cnt = n; // cnt连通块个数
    F(m)
    {
        cin >> u >> v;
        a[u].emplace_back(v, i), a[v].emplace_back(u, i);
    }
    F3(i, 1, n)
    {
        if (deg[i])
            continue; // 只主动处理0度点
        bool flag = 0;
        for (auto k : a[i])
        {
            int to = k.first, id = k.second;
            if (s[id] || deg[to])
                continue;
            s[id] = true, deg[to]++, deg[i]++, flag = 1; // 0 helps 0
            cnt--;
            break;
        }
        if (!flag) // 随便选一个
        {
            auto k = a[i].back();
            int to = k.first, id = k.second;
            s[id] = true, deg[to]++, deg[i]++, flag = 1;
            cnt--;
        }
    }
    if (cnt == 1)
    {
        cout << -1 << endl;
    }
    else
    {
        cout << m - n + cnt << endl;
        F3(i, 1, n)
        {
            for (auto k : a[i])
            {
                int to = k.first, id = k.second;
                if (!s[id])
                {
                    cout << i << ' ' << to << endl;
                    s[id] = 1;
                }
            }
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}