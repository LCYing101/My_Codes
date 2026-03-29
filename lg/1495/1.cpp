#include <bits/stdc++.h>
using namespace std;
using ll = __int128;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int __int128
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
inline int read()
{
    char c = getchar();
    int x = 0, s = 1;
    while (c < '0' || c > '9')
    {
        if (c == '-')
            s = -1;
        c = getchar();
    }
    while (c >= '0' && c <= '9')
    {
        x = x * 10 + c - '0';
        c = getchar();
    }
    return x * s;
}
void write(int x)
{
    if (x > 9)
        write(x / 10);
    putchar(x % 10 | 48);
}
tuple<ll, ll, ll> exgcd(ll a, ll b)
{
    if (b == 0)
    {
        return {a, 1, 0};
    }
    auto [g, x1, y1] = exgcd(b, a % b);
    // a = b*(a/b) + (a%b)
    ll x = y1;
    ll y = x1 - (a / b) * y1;
    return {g, x, y};
}
// 求 a 在模 m 下的乘法逆元
// 如果不存在逆元，返回 -1
ll mod_inverse(ll a, ll m)
{
    auto [g, x, y] = exgcd(a, m);
    if (g != 1)
    {
        return -1; // 无逆元
    }
    // 调整到 [0, m-1] 范围
    return (x % m + m) % m;
}
void solve()
{
    int n;
    n = read();
    VI m(n + 1), a(n + 1);
    F(n)
    m[i] = read(),
    a[i] = read();
    // x = b (mod a)
    ll M = 1;
    F(n)
    M *= m[i];
    ll ans = 0;
    F(n)
    {
        int M_i = M / m[i];
        int t = mod_inverse(M_i, m[i]);
        t = (t + m[i]) % m[i];
        ans += (a[i] % M * M_i % M) * t % M;
        ans %= M;
    }
    write((ans + M) % M);
}

signed main(int argc, char **argv)
{
    // ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}