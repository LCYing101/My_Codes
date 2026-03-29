#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define INF 2147483647
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 2e5 + 5;
/* 定义全局变量 */
ll query(int type, int l, int r)
{
    ll x;
    cout << type << ' ' << l << ' ' << r << flush << endl;
    cin >> x;
    return x;
}
void solve()
{
    ll n;
    cin >> n;
    ll sum = n * (n + 1) / 2;
    ll diff = query(2, 1, n) - sum;
    int l = 1, r = n;
    while (l < r)
    {
        int mid = (l + r) >> 1;
        ll val1 = query(1, 1, mid);
        ll val2 = query(2, 1, mid);
        if (val1 < val2)
            r = mid;
        else
            l = mid + 1;
    }
    cout << "! " << l << ' ' << l + diff - 1 << flush << endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}