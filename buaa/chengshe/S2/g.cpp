#include <iostream>
#include <cmath>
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
/* 定义全局变量 */
int x[25], n, k, ans;
void check(int sum)
{
    F3(i, 2, sqrt(sum))
    if (!(sum % i))
        return;
    ans++;
}
void dfs(int i, int lst, int sum)
{
    if (i == k)
    {
        check(sum);
        return;
    }
    F3(j, lst + 1, n)
    dfs(i + 1, j, sum + x[j]);
}
signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    cin >> n >> k;
    F(n)
    cin >> x[i];
    dfs(0, 0, 0);
    cout << ans << endl;
    return 0;
}