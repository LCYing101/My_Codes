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
const int maxn = 300 + 5;
int a[maxn], f1[maxn][maxn], pre[maxn];
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    F(n) cin >> a[i], pre[i] = pre[i - 1] + a[i];
    //
    F3(len, 2, n)
    {
        F3(i, 1, n) // i <= 2*n+1-len
        {
            if (i + len - 1 > n)
                break;
            int l = i, r = i + len - 1, _min = INF;
            F3(k, l, r - 1)
            _min = min(_min, f1[l][k] + f1[k + 1][r]);
            f1[l][r] = _min + pre[r] - pre[l - 1];
        }
    }
    cout << f1[1][n] << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();

    return 0;
}