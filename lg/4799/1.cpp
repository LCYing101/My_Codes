#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 1048600;
ll n, m, k[50], mid, a[maxn], b[maxn];
/* 定义全局变量 */
void dfs(ll l, ll r, ll sum, ll *a)
{
    if (sum > m)
        return;
    if (l > r) // 搜索完了才存
    {
        a[++a[0]] = sum;
        return;
    }
    dfs(l + 1, r, sum + k[l], a); // 对应选和不选
    dfs(l + 1, r, sum, a);
}
void solve()
{
    ll ans = 0;
    cin >> n >> m;
    mid = n / 2;
    F(n) cin >> k[i];
    dfs(1, mid, 0, a);
    dfs(mid + 1, n, 0, b);
    sort(a + 1, a + a[0] + 1);//有序化，方便二分
    F3(i, 1, b[0])
    {
        ll l = 1, r = a[0], res;
        while (l <= r)//要最后一个满足条件的元素的下标,即组合个数
        {
            ll mid = (l + r) >> 1;
            if (a[mid] + b[i] <= m)
                l = mid + 1, res = mid;
            else
                r = mid - 1;
        }
        ans += res;
    }
    cout << ans << endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}