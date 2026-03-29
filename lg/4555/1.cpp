#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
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

const int maxn = 2e5 + 5;

/* 定义全局变量 */
VI ml(3 * maxn, 0), mr(3 * maxn, 0);
string t = "^";
VI manacher(string s)
{
    // 预处理字符串
    for (char c : s)
        t += "#", t += c;
    t += "#$";
    // 成奇数长(2n+3)
    int n = t.size();
    vector<int> p(n, 0); // p[i] 表示以 i 为中心的最长回文半径
    int mid = 0, r = 0;  // mid 为当前最右回文串的中心，r 为其右边界
    F3(i, 1, n - 2)
    {
        // 利用对称性初始化 p[i]
        if (i < r)
            p[i] = min(p[2 * mid - i], r - i); // 保证已知
        else
            p[i] = 1;
        while (t[i + p[i]] == t[i - p[i]])
            p[i]++;
        // 维护最右回文串
        if (i + p[i] > r)
            r = i + p[i], mid = i;

        // 用p[i]更新左右端点的l r
        ml[i + p[i] - 1] = max(ml[i + p[i] - 1], p[i] - 1);
        mr[i - p[i] + 1] = max(mr[i - p[i] + 1], p[i] - 1);
    }
    // b#a#a#a#c p[i]=4
    return p;
}
void solve()
{
    string s;
    cin >> s;
    VI p = manacher(s);
    int n = p.size();
    F3(i, 2, n-1)
    {
        if(t[i] == '#')
        mr[i] = max(mr[i], mr[i - 2] - 2);
    }
    rof(i, n-1, 2)
    {
        if(t[i] == '#')
        ml[i] = max(ml[i], ml[i + 2] - 2);
    }
    int _max = 0;
    F3(i, 1, n)
    {
        if (t[i] == '#' && ml[i] && mr[i])
        {
                _max = max(_max, ml[i] + mr[i]);
        }
    }
    // cout << t << endl;
    // F3(i, 0, n - 1)
    // {
    //     cout << p[i];
    // }
    // cout << endl;
    // F3(i, 0, n - 1)
    // {
    //     cout << ml[i];
    // }
    // cout << endl;
    // F3(i, 0, n - 1)
    // {
    //     cout << mr[i];
    // }
    // cout << endl;
    cout << _max << endl;
    // 长度2*n+3 因为不重合 ll rr都只看'#'
    // 需要更新ll[i] rr[i] i为回文串右 左端点的最大半径
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}