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
const ll MOD1 = 1e9 + 7, MOD2 = 1e9 + 9, base1 = 131, base2 = 13331;
/* 定义全局变量 */

P get_hash(string &s)
{
    int n = s.size();
    int t1 = s[0], t2 = s[0];
    F3(i, 1, n - 1)
    t1 = (t1 * base1 + s[i]) % MOD1, t2 = (t2 * base2 + s[i]) % MOD2;
    return {t1, t2};
}
void solve()
{
    int n;
    cin >> n;
    vector<P> a;
    string str;
    F(n)
    {
        cin >> str;
        a.push_back(get_hash(str));
    }
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    cout << a.size() << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}