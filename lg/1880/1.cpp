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
const int maxn = 200 + 5;
int a[maxn], f1[maxn][maxn], f2[maxn][maxn], pre[maxn], s[maxn][maxn];
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    F(n) cin >> a[i], a[n + i] = a[i], pre[i] = pre[i - 1] + a[i];
    F3(i, n + 1, 2 * n)
    pre[i] = pre[i - 1] + a[i];
    F3(i, 1, 2 * n - 1)
    s[i][i + 1] = i, f1[i][i + 1] = f2[i][i + 1] = a[i] + a[i + 1];
    //
    F3(len, 3, n)
    {
        F3(i, 1, 2 * n + 1 - len) // i <= 2*n+1-len
        {
            // f [i][i+len-1]
            int l = i, r = i + len - 1, _min = INF;
            F3(k, s[l][r - 1], s[l + 1][r])
            if (f1[l][k] + f1[k + 1][r] < _min)
                s[l][r] = k, _min = f1[l][k] + f1[k + 1][r];
            f1[l][r] = _min + pre[r] - pre[l - 1];

            f2[l][r] = max(f2[l + 1][r], f2[l][r - 1]) + pre[r] - pre[l - 1];
        }
    }
    // 4 5 9 4 4 5 9
    // 44 44 35 22
    int ans1 = INF, ans2 = 0;
    F3(i, 1, n)
    {
        // printf("f1[%d][%d]=%lld\n",i,i+n-1,f1[i][i+n-1]);
        ans1 = min(ans1, f1[i][i + n - 1]),
        ans2 = max(ans2, f2[i][i + n - 1]);
    }
    cout << ans1 << endl
         << ans2 << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}