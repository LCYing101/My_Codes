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
int f[100][100];
int root[100][100];
void print(int l, int r)
{
    if (l > r)
        return;
    cout << root[l][r] << ' ';
    print(l, root[l][r] - 1), print(root[l][r] + 1, r);
}
void solve()
{
    int n;
    cin >> n;
    VI a(n + 1);
    F(n) cin >> a[i], f[i][i] = a[i], root[i][i] = i;
    F3(i, 1, n)
    f[i][i - 1] = 1;
    F3(len, 2, n)
    {
        F3(i, 1, n - len + 1)
        {
            // i ~ i+len-1(j)
            int j = i + len - 1;
            F3(k, i, i + len - 1)
            {
                if (f[i][k - 1] * f[k + 1][j] + a[k] > f[i][j])
                    f[i][j] = f[i][k - 1] * f[k + 1][j] + a[k], root[i][j] = k;
            }
        }
    }
    cout << f[1][n] << endl;
    print(1, n);
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}