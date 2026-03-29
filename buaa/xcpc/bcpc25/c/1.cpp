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
const int maxn = 2e5 + 5;
int n, usd[23], a[23], k, bat[20], sum, _min=INF;
/* 定义全局变量 */
void dfs(int s, int lst)
{ // sta=0 不要重复枚举
    if (s >= k)
    {
        // if(!bat[lst])
        bat[lst] = 1;
        return;
    }
    F3(i, 1, n)
    {
        if (usd[i])
            continue;
        if (s + a[i] >= k)
        {
            bat[i] = 1;
            continue;
        }
        usd[i] = 1;
        dfs(s + a[i], i);
        usd[i] = 0;
    }
}
void solve()
{
    cin >> n >> k;
    F(n)
    {
        cin >> a[i];
        sum += a[i];
        _min = min(_min,a[i]);
    }
    // sort(a + 1, a + n + 1);
    k = (k-1) % sum + 1;
    k = min(k, sum + 1 - k);
    if (k <= _min)
    {
        F(n) cout << i << ' ';
        cout << '\n';
        return;
    }
    
    dfs(0, 0);
    F(n) if (bat[i]) cout << i << ' ';
    cout << '\n';
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}