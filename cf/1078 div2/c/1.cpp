#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 1e5 + 5;
int n, k, b[maxn];
/* 定义全局变量 */
bool check(int m)
{
    // 过1
    int cmp;
    F3(i, 0, m - 1)
    {
        cmp = b[i];
        for (int j = i; j < n; j += m)
        {
            cmp &= b[j];
            if (cmp == 0)
                return 0;
        }
    }
    return 1;
}
void solve()
{
    cin >> n >> k;
    F3(i, 0, n - 1)
    b[i] = 0;

    string s[k + 1];
    F(k) cin >> s[i];

    F(k)
    {
        F3(j, 0, n - 1)
        b[j] |= 1 << (s[i][j] - 'a');
    }
    vector<int> v;
    F3(i, 1, n)
    {
        if (n % i == 0)
            v.emplace_back(i);
    }
    int l = 0, r = v.size() - 1, mid;
    while (l <= r)
    {
        mid = (l + r) >> 1;
        if (!check(v[mid]))
            l = mid + 1;
        else
            r = mid - 1;
    }
    int cmp;
    string ans;
    F3(i, 0, l - 1)
    {
        cmp = b[i];
        for (int j = i; j < n; j += l)
            cmp &= b[j];
        
        int width = 63 - __builtin_clzll(cmp);
        ans = ans + (char)('a' + width);
    }
    F(n / l)
        cout << ans;
    cout << endl;
    return;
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