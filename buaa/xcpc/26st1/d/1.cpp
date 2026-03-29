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
    int n, q, sum_all = 0;
    cin >> n >> q;
    VI a(n + 1);
    set<int> ones;
    F(n)
    {
        cin >> a[i], sum_all += a[i];
        if (a[i] == 1)
            ones.insert(i);
    }
    int opt, tmp1, tmp2;
    while (q--)
    {
        cin >> opt;
        if (opt == 1)
        {
            cin >> tmp1;
            if (tmp1 > sum_all)
            {
                cout << "NO\n";
                continue;
            }

            if (tmp1 % 2 == sum_all % 2)
                cout << "YES\n";
            else
            {
                if (ones.empty())
                {
                    cout << "NO\n";
                    continue;
                }
                int left = *ones.begin(), right = *ones.rbegin();
                if (sum_all - 2LL * (left - 1) - 1 >= tmp1 || sum_all - 2LL * (n - right) - 1 >= tmp1)
                    cout << "YES\n";
                else
                    cout << "NO\n";
            }
        }
        else
        {
            cin >> tmp1 >> tmp2;
            if (a[tmp1] == tmp2)
                continue;
            sum_all += tmp2 - a[tmp1];
            a[tmp1] = tmp2;
            if (tmp2 == 1)
                ones.insert(tmp1);
            else
                ones.erase(tmp1);
        }
    }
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