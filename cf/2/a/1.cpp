#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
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
    int n, sco[1005];
    string s[1005];
    cin >> n;
    map<string, int> m;
    F(n)
    {
        cin >> s[i] >> sco[i];
        m[s[i]] += sco[i];
    }
    int _max = -INF;
    vector<string> tobe;
    for (auto const &[key, val] : m)
    {
        if (val > _max)
            _max = val, tobe.clear(), tobe.emplace_back(key);
        if (val == _max)
            tobe.emplace_back(key);
    }
    if (tobe.size() == 1)
    {
        cout << tobe[0] << endl;
        return;
    }
    m.clear();
    F(n)
    {
        m[s[i]] += sco[i];
        if (m[s[i]] >= _max)
        {
            bool flag = 0;
            for (auto ss : tobe)
            {
                if (ss == s[i])
                {
                    flag = 1;
                    break;
                }
            }
            if (flag)
            {
                cout << s[i] << endl;
                return;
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