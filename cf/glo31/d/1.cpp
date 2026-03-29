#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e6 + 5;
int x[maxn];
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    vector<int> dx(n + 5);
    F(n)
    {
        cin >> x[i];
    }
    F(n - 1)
    dx[i] = x[i + 1] - x[i];
    int l = 1, r = 1, crt = 0, cnt = 0;
    int l_val = -INF, r_val = INF;
    while (r < n)
    {
        // 更新x的区间 如果l达到r 是否满足与r+1的约束
        if ((r - l) % 2)
        {
            l_val = max(l_val, crt - dx[r]);
            r_val = min(r_val, crt);
        }
        else
        {
            l_val = max(l_val, -crt);
            r_val = min(r_val, dx[r] - crt);
        }
        if (l_val < r_val)
            cnt++, crt = dx[r] - crt, r++; // 满足约束 提前认为r+1属于该组
        else
            l = r, cnt--, crt = 0, l_val = -INF, r_val = INF; // 不满足 倒退结果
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