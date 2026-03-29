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
    int n, k;
    cin >> n >> k;
    VI a(n + 1), b(n + 1);
    F(n) cin >> a[i];
    F(n) cin >> b[i];
    VI bat(n + 1, 0);
    F3(i, 1, n)
    {
        if (b[i] == -1)
            continue;
        if (bat[b[i]])
        {
            cout << "NO\n";
            return;
        }
        bat[b[i]]++;
    }
    // b中有两个相同的数 必定NO 如果在k内显然 在k外其中一个必无效显然
    // 试图贪心去填 然后检验合法性
    queue<int> q;
    F(n)
    if (!bat[a[i]])
        q.push(a[i]);
    F(n)
    if (b[i] == -1)
        b[i] = q.front(), q.pop();
    VI bat1(n + 1), bat2(n + 1);
    F3(i, 1, k)
    bat1[a[i]]++, bat2[b[i]]++;
    F3(j, 1, k)
    {
        if (bat1[a[j]] != bat2[a[j]])
        {
            cout << "NO\n";
            return;
        }
    }
    F3(i, k + 1, n)
    {
        bat1[a[i - k]]--, bat2[b[i - k]]--, bat1[a[i]]++, bat2[b[i]]++;
        if (bat1[a[i - k]] != bat2[a[i - k]] || bat1[b[i - k]] != bat2[b[i - k]] || bat1[a[i]] != bat2[a[i]] || bat1[b[i]] != bat2[b[i]])
        {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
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