#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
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

const int maxn = 2e5 + 5;
const int MOD1 = 1e9 + 7;
ull pw[100005];

void solve()
{
    int n, t, q;
    if (!(cin >> n >> t >> q))
        return;

    ull target_hash = 0;
    int t1;
    F3(i, 0, t - 1)
    cin >> t1, target_hash += pw[t1];

    vector<vector<int>> sub_s(n + 1);
    F3(i, 1, n)
    {
        int len;
        cin >> len;
        sub_s[i].resize(len);
        F3(j, 0, len - 1)
            cin >> sub_s[i][j];
    }

    int m;
    cin >> m;
    vector<int> idx(m + 1);

    // 构造单个周期(m次操作)拼接出的字符串 B，并记录每次操作后的长度前缀和
    vector<int> B;
    vector<int> len_after(m + 1, 0);
    F(m)
    {
        cin >> idx[i];
        len_after[i] = len_after[i - 1] + sub_s[idx[i]].size();
        for (int c : sub_s[idx[i]])
        {
            B.push_back(c);
        }
    }
    // L是循环节长度
    int L = B.size();

    // 预处理 B 的哈希 保证长度至少为 L + t
    vector<int> eval_S(L + t);
    F3(i, 0, L + t - 1)
    {
        eval_S[i] = B[i % L];
    }

    // window_hash[i] 表示在循环节中，以第 i 个字符为起点的，长度为 t 的子串的哈希值
    vector<ull> window_hash(L);
    ull crt_hash = 0;
    F3(i, 0, t - 1)
    {
        crt_hash += pw[eval_S[i]];
    }

    F3(i, 0, L - 1)
    {
        window_hash[i] = crt_hash;
        crt_hash -= pw[eval_S[i]], crt_hash += pw[eval_S[i + t]];
    }

    int K = q / m, Rem = q % m;
    int ans = 0;
    // 注意是对每次操作后判断
    F3(j, 1, m)
    {
        // 对于第 j 次操作，算出它的末尾在循环节里的相对位置
        // 我们要取最后 t 个字符，所以起点是 总长度 - t
        int start_idx = (len_after[j] - t + L) % L;

        if (window_hash[start_idx] == target_hash)
        {
            // 1-based 在周期中的最大最小出现排名
            int max_k = (j <= Rem) ? K + 1 : K, min_k = 1;

            if (t > len_after[j])
            {
                // 加几个周期长度够 t
                min_k += (t - len_after[j] + L - 1) / L;
            }

            if (min_k <= max_k)
                ans += (max_k - min_k + 1);
        }
    }
    window_hash.clear(),B.clear(),sub_s.clear(),eval_S.clear();
    cout << ans << endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    pw[0] = 1;
    F3(i, 1, 100000)
    {
        pw[i] = pw[i - 1] * MOD1;
    }
    solve();
    return 0;
}