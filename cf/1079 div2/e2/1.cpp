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
// #define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9

VI ask(int k)
{
    cout << '?' << ' ' << k << endl
         << flush;
    int q;
    cin >> q;
    VI qr(q);
    int tmp;
    for (auto &i : qr)
        cin >> i;
    return qr;
}
void check(VVI &a, int n)
{
    F3(i, 1, n)
    {
        cout << i << ':';
        for (auto &v : a[i])
            cout << v << ',';
        cout << endl;
    }
}
void calc(int u, VI &cnt, VVI &a)
{
    if (cnt[u] != -1)
        return;
    cnt[u] = 1;
    for (auto &v : a[u])
    {
        calc(v, cnt, a);
        cnt[u] += cnt[v];
    }
}
void solve()
{
    int n, m = 0;
    cin >> n;
    VVI a(n + 1);
    // 记忆化搜索
    VI cnt(n + 1, -1); // 以i为根的子树大小
    VI pre = {0}, cur;
    int k = 2;
    while (1)
    {
        cur = ask(k);
        if (cur.empty())
            break;
        // 关键性质:后缀不一样 说明字典树出现分叉 子树所有边均已访问
        // 找前缀
        int com_pre = 0; // LCP长度/第一个不同的下标
        F3(i, 0, min(pre.size() - 1, cur.size() - 1))
        {
            if (pre[i] != cur[i])
                break;
            com_pre++;
        }

        // 已退出字典树中以pre[com_pre]为根的子树
        if (pre.size() > com_pre)
        {
            // dp计算cnt
            calc(pre[com_pre], cnt, a);
        }

        // 通过边界点找到新边
        if (com_pre > 0)
        {
            a[cur[com_pre - 1]].push_back(cur[com_pre]);
            m++;
        }

        // 跳转k
        if (cnt[cur[com_pre]] == -1)
            // 如果是新子树 正常遍历
            k++;
        else
            // 之前访问过 全部跳过
            k += cnt[cur[com_pre]];

        pre = cur;
    }

    cout << "! " << m << endl;
    F3(u, 1, n)
    {
        for (auto &v : a[u])
            cout << u << ' ' << v << endl;
    }
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}