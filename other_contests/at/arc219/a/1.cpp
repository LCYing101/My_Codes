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
    int n, m;
    cin >> n >> m;
    vector<string> s(n + 1);
    F(n) cin >> s[i];
    int jc = 1;
    F(m)
    jc <<= 1;
    if (n == jc)
    {
        cout << "No\n";
        return;
    }
    cout << "Yes\n";
    sort(s.begin() + 1, s.end());
    // n个字符串 长度为m
    int l_idx = 1, r_idx = n;
    F3(i, 0, m - 1)
    {
        // 每次挑一个最多的输出
        if (l_idx > r_idx)
        {
            // [i,m-1]
            F3(j,i,m-1) cout << 1;
            break;
        }
        int l = l_idx, r = r_idx, mid;
        int bd = l;
        while (l <= r)
        {
            mid = (l + r) >> 1;
            if (s[mid][i] == s[l_idx][i])
                l = mid + 1, bd = mid;
            else
                r = mid - 1;
        }
        // l_idx~bd bd+1~r_idx
        if (bd - l_idx + 1 >= r_idx - bd)
        {
            cout << s[l_idx][i];
            l_idx = bd + 1;
        }
        else
        {
            cout << s[r_idx][i];
            r_idx = bd;
        }
    }
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}