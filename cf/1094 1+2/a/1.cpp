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
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    VI a;
    int tmp;
    F(n) cin >> tmp, a.push_back(100 / tmp);
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    // 只要1~100都能就行了
    vector<bool> flag(101, 0);
    for (auto &i : a)
    {
        if (flag[i])
            continue;
        for (int j = i; j <= 100; j += i)
            flag[j] = 1;
    }
    bool yes = 1;
    F3(i, 1, 100)
    if (!flag[i])
    {
        yes = 0;
        break;
    }
    if (yes)
        cout << "YES\n";
    else
        cout << "NO\n";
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