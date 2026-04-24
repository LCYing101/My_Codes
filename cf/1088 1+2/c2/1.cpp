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
    // [l,r] -> [l+1,r+1] 时 需要(a[l]==a[r+1]&&b[l]==b[r+1]) | (a[l]==b[l] && a[r+1]==b[r+1])
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    vector<int> b(n);
    for (int i = 0; i < n; ++i)
        cin >> b[i];

    bool possible = true;
    vector<int> a_u_counts(n + 1, 0); // 记录 a 中均匀链可用值的频次
    vector<int> req_u;                // 记录 b 中均匀链被强制要求的取值

    // 遍历模 k 的 k 条链
    for (int r = 0; r < k; ++r)
    {
        bool is_uniform = true;
        int first_val = a[r];

        // 检查当前链在 a 中是否为均匀链
        for (int j = r; j < n; j += k)
        {
            if (a[j] != first_val)
            {
                is_uniform = false;
                break;
            }
        }

        if (!is_uniform)
        {
            // 如果是非均匀链，b 中非 -1 的值必须严格等于 a
            for (int j = r; j < n; j += k)
            {
                if (b[j] != -1 && b[j] != a[j])
                {
                    possible = false;
                }
            }
        }
        else
        {
            // 如果是均匀链，b 中非 -1 的值必须全部相同
            int req_val = -1;
            for (int j = r; j < n; j += k)
            {
                if (b[j] != -1)
                {
                    if (req_val == -1)
                    {
                        req_val = b[j];
                    }
                    else if (req_val != b[j])
                    {
                        possible = false;
                    }
                }
            }
            if (possible)
            {
                a_u_counts[first_val]++; // 将该均匀链在 a 的取值加入可用库存
                if (req_val != -1)
                {
                    req_u.push_back(req_val); // 记录 b 占用的需求值
                }
            }
        }
    }

    if (!possible)
    {
        cout << "NO\n";
        return;
    }

    // 校验：所有均匀链的需求值是否能被对应的 a 的库存满足
    for (int val : req_u)
    {
        if (a_u_counts[val] > 0)
        {
            a_u_counts[val]--;
        }
        else
        {
            possible = false;
            break;
        }
    }

    if (possible)
    {
        cout << "YES\n";
    }
    else
    {
        cout << "NO\n";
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