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
    string s;
    cin >> n >> s;
    vector<int> a(n), c(n);
    F3(i, 0, n - 1)
        cin >> a[i];
    F3(i, 0, n - 1)
        cin >> c[i];

    F3(i, 1, n - 1)
    {
        if (c[i] < c[i - 1])
        {
            cout << "No\n";
            return;
        }
    }

    if (s[0] == '1')
    {
        if (a[0] != c[0])
        {
            cout << "No\n";
            return;
        }
    }
    else
    {
        a[0] = c[0];
    }

    // 记录所有更新节点 p
    vector<int> p;
    p.push_back(0); // 0-idx，起始位置
    for (int i = 1; i < n; i++)
    {
        if (c[i] > c[i - 1])
        {
            p.push_back(i);
        }
    }

    // 遍历每一个被关键节点切分出的区间 (L, R]
    for (int j = 0; j + 1 < p.size(); j++)
    {
        int L = p[j];
        int R = p[j + 1];
        int req_sum = c[R] - c[L]; // 该区间需要的总和

        vector<int> unk;
        int known_sum = 0;
        for (int i = L + 1; i <= R; i++)
        {
            if (s[i] == '0')
            {
                unk.push_back(i);
            }
            else
            {
                known_sum += a[i];
            }
        }

        // 贪心构造
        if (unk.size() == 1)
        {
            a[unk[0]] = req_sum - known_sum;
        }
        else if (unk.size() >= 2)
        {
            a[unk[0]] = -1000000000000000LL;
            for (int x = 1; x < unk.size() - 1; x++)
            {
                a[unk[x]] = 0;
            }
            a[unk.back()] = req_sum - known_sum - a[unk[0]];
        }
    }

    int last_p = p.back();
    if (last_p < n - 1)
    {
        vector<int> unk;
        for (int i = last_p + 1; i < n; i++)
        {
            if (s[i] == '0')
            {
                unk.push_back(i);
            }
        }
        if (!unk.empty())
        {
            a[unk[0]] = -1000000000000000LL;
            for (int x = 1; x < unk.size(); x++)
            {
                a[unk[x]] = 0;
            }
        }
    }

    // 验证
    int curr_sum = a[0],curr_max = a[0];
    if (curr_max != c[0])
    {
        cout << "No\n";
        return;
    }
    for (int i = 1; i < n; i++)
    {
        curr_sum += a[i];
        curr_max = max(curr_max, curr_sum);
        if (curr_max != c[i])
        {
            cout << "No\n";
            return;
        }
    }
    cout << "Yes\n";
    F3(i, 0, n - 1)
        cout << a[i] << ' ';
    cout << endl;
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