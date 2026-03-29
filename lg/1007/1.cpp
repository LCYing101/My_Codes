#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 2e5 + 5;
int l, n, a[5005];
/* 定义全局变量 */
void init()
{
    cin >> l >> n;
    F(n) cin >> a[i];
}
void solve()
{
    int _min = 0, _max = 0;
    F(n)
    {
        _min=max(_min,min(a[i],l+1-a[i]));
        _max=max(_max,max(a[i],l+1-a[i]));
    }
    cout << _min << ' ' << _max << endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    solve();
    return 0;
}
