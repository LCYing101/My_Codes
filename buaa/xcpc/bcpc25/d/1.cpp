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
///////////////////////
/* 定义全局变量 */
void solve()
{
    int tmp, pre[505][505],n, m;
    cin >> n >> m;
    F3(i, 1, n)
    F3(j, 1, m)
    {
        cin >> tmp;
        tmp -= 1;
        pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + tmp;
    }
    ll ans = 0;
    int cnt[(int)1e6+5];
    F3(i, 1, n)
    {
        F3(j, i, n)
        {
            cnt[n*m] = 1;
            F3(k,1,m)
                ans += cnt[pre[j][k] - pre[i - 1][k]+n*m]++;
            F3(k,1,m) cnt[pre[j][k] - pre[i - 1][k]+n*m]--;
        }
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}