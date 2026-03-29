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
void solve()
{
    ll n, ans = 0;
    cin >> n;
    while (n > 2)
    {
        // if (n % 3 == 2)
        // {
        //     ans += n / 3;
        //     n = n / 3 + 2;
        // }
        // else if (n % 3 == 1)
        // {
        //     ans += n / 3;
        //     n = n / 3 + 1;
        // }
        // else
        // {
        //     ans += n / 3;
        //     n /= 3;
        // }
        ans += n/3;
        n = n/3 + n%3;
    }
    cout << ans <<endl;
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