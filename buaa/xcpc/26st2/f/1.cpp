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
int primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41,
                43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};
void solve()
{
    int n;
    cin >> n;
    VI a(n + 1);
    bool sta = 1;
    F(n)
    cin >> a[i];
    sort(a.begin()+1,a.end());
    F3(i, 2, n)
    if (a[i] == a[i - 1])
        sta = 0;
    if (!sta)
    {
        cout << "NO\n";
        return;
    }
    for (int &num : primes)
    {
        VI cnt(num, 0);
        F(n)
        cnt[a[i] % num]++;
        bool tmp_y = 0;
        for (auto _cnt : cnt)
            if (_cnt < 2)
                tmp_y = 1;
        
        if (!tmp_y)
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