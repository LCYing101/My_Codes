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
int gcd(int a, int b)
{
    if (b == 0)
        return a;
    return gcd(b, a % b);
}
void solve()
{
    int n;
    cin >> n;
    VI a(n + 1), b(n + 1);
    F(n) cin >> a[i];
    F(n) cin >> b[i];
    // 对每一个a_i 可用<=b_i(!=a_i)的正整数代替 让任意子段gcd仍然与之前相同
    // 求最大操作次数 预想改变一个数对其他位置不产生影响
    // 倒序处理 记忆化后缀gcd
    // easy下 b_i == a_i
    // 贪心 只需考虑相邻两项 因为多于两项的部分gcd都是其因数之一
    VI _min(n + 1);
    _min[1] = gcd(a[1], a[2]), _min[n] = gcd(a[n], a[n - 1]);
    F3(i, 2, n - 1)
    {
        int left = gcd(a[i], a[i + 1]), right = gcd(a[i], a[i - 1]);
        _min[i] = left * right / gcd(left, right);
    }
    int cnt = 0;
    F(n)
    if (_min[i] < a[i]) cnt++;
    cout << cnt << endl;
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