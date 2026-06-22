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
void solve()
{
    int n;
    cin >> n;

    string S, T;
    cin >> S >> T;
    int s_Y = 0, t_Y = 0;
    F3(i, 0, n - 1)
    {
        if (S[i] == 'Y')
            s_Y++;
        if (T[i] == 'Y')
            t_Y++;
    }
    if (s_Y != t_Y)
    {
        cout << 0 << endl;
        return;
    }

    int m = 0; // 记录成功匹配的字符数量
    int t_ptr = n - 1;

    F3(i, 0, n - 1)
    {
        // 在 T 的剩余部分中寻找能匹配当前 S[i] 的字符
        while (t_ptr >= 1 && T[t_ptr] != S[i])
        {
            t_ptr--;
        }

        if (t_ptr >= 1 && T[t_ptr] == S[i])
        {
            m++;
            t_ptr--;
        }
        else
        {
            break;
        }
    }

    int ans = 0;
    for (int k = 0; k <= m; ++k)
    {
        if (S[k] == T[0])
        {
            ans += k + 1;
        }
    }

    cout << ans << endl;
}
signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}