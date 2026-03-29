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
int gcd(int a, int b)
{
    return b == 0 ? a : gcd(b, a % b);
}
void solve()
{
    int a, b, c, m;
    cin >> a >> b >> c >> m;
    // cout << 6LL * (m/a+m/b+m/c-m*a*b/gcd(a,b)-m*a*c/gcd(a,c)-m*b*c/gcd(b,c)+m*a*b*c/gcd(a,gcd(b,c))) << endl;
    int _ab = a * b / gcd(a, b), _ac = a * c / gcd(a, c), _bc = b * c / gcd(b, c), _abc = _ab*c/gcd(_ab,c);
    // cout << 6*(m/a)-3*(m/_ab)-3*(m/_ac)+2*(m/_abc) << ' ';
    // cout << 6*(m/b)-3*(m/_ab)-3*(m/_bc)+2*(m/_abc) << ' ';
    // cout << 6*(m/c)-3*(m/_ac)-3*(m/_bc)+2*(m/_abc) << endl;
    int suma, sumb, sumc;
    suma = 2LL * (m / _abc) + 3LL * (m / _ab - m / _abc) + 3LL * (m / _ac - m / _abc) + 6LL * (m / a - m / _ab - m / _ac + m / _abc) ;
    sumb = 2LL * (m / _abc) + 3LL * (m / _ab - m / _abc) + 3LL * (m / _bc - m / _abc) + 6LL * (m / b - m / _ab - m / _bc + m / _abc) ;
    sumc = 2LL * (m / _abc) + 3LL * (m / _ac - m / _abc) + 3LL* (m / _bc - m / _abc) + 6LL * (m / c - m / _bc - m / _ac + m / _abc) ;
    cout << suma << ' ' << sumb << ' ' << sumc << endl;
    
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