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
int to[10] = {1, 0, 0, 0, 1, 0, 1, 0, 2, 1};
void solve()
{
    int x, k;
    cin >> x >> k;
    if (k == 0)
    {
        cout << x << endl;
        return;
    }
    string s = to_string(x);
    vector<string> pre = {s};
    string des;
    while (1)
    {
        string &crt = pre.back();
        int cnt = 0;
        for (auto &i : crt)
            cnt += to[i - '0'];
        bool find = 0;
        string tmp = to_string(cnt);
        for (auto &i : pre)
        {
            if (i == tmp)
            {
                find = 1;
                des = i;
                break;
            }
        }
        if (find)
            break;
        pre.push_back(to_string(cnt));
        k--;
        if (k == 0)
        {
            cout << cnt << endl;
            return;
        }
    }
    vector<string> cycle(find(pre.begin(), pre.end(), des), pre.end());
    int cycle_len = cycle.size();
    k = (k - 1) % cycle_len;
    cout << cycle[k] << endl;
    // 循环节为cycle_len 剩余k次操作
    // 操作0次->cycle[len-1] cycle_len次->cycle[len-1]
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