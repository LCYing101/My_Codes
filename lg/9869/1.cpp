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
int cc;
const int T = maxn, F = -maxn, U = 0;
int fa[maxn + 5], n;
bool book[300005];
int find(int x)
{
    int re;
    if (x == T || x == F)
        re = x;
    else if (book[n - x] || x == U)
        re = U;
    else if (book[x + n])
        re = T;
    else if (x < 0)
    {
        if (x == -fa[-x])
            re = x;
        else
        {
            book[x + n] = 1;
            re = find(-fa[-x]); // 这里注意细节
            book[x + n] = 0;    // 清空
        }
    }
    else
    {
        if (x == fa[x])
            re = x;
        else
        {
            book[x + n] = 1;
            re = fa[x] = find(fa[x]);
            book[x + n] = 0; // 清空
        }
    }
    return re;
}
void solve()
{
    int m;
    cin >> n >> m;
    F(n)
    fa[i] = i;
    char opt;
    int u, v;
    F(m)
    {
        cin >> opt;
        if (opt == '-')
        {
            cin >> u >> v;
            fa[u] = -fa[v];
        }
        else if (opt == '+')
        {
            cin >> u >> v;
            fa[u] = fa[v];
        }
        else
        {
            cin >> u;
            if (opt == 'T')
                fa[u] = T;
            else if (opt == 'U')
                fa[u] = U;
            else
                fa[u] = F;
        }
    }
    int cnt = 0;
    F(n)
    if (find(i) == U)
        cnt++;
    cout << cnt << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    cin >> cc;
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}