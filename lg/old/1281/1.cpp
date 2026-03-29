#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
const ll maxm = 500 + 5; // 点与边的数量
ll m, k, b[maxm], _min = 0x7f7f7f7f, sum;

/* 定义全局变量 */
void init()
{
    cin >> m >> k;
    F(m)
    {
        cin >> b[i];
        _min = min(_min, b[i]);
        sum += b[i];
    }
}
bool check(ll n) //
{
    ll temp = 0, cnt = 1;
    for (int i = m; i >= 1; i--)
    {
        if (temp + b[i] > n)
        {
            temp = b[i];
            cnt++;
        }
        else
            temp += b[i];
    }
    return cnt <= k;
}
ll bs_search(ll l, ll r)
{
    ll mid;
    while (l < r)
    {
        mid = (l + r) >> 1;
        if (!check(mid)) //
            l = mid + 1;
        else
            r = mid;
    }
    return r;
}
ll ans[maxm];
int main(int argc, char *argv[])
{
    init();
    ll _max = bs_search(_min, sum), cnt = m;
    // cout << _max << endl;
    for (int i = k; i >= 1; i--) // 从最大的人开始枚举
    {
        int temp = 0;
        while (temp + b[cnt] <= _max && cnt > 0)
        {
            temp += b[cnt]; // 当前位置的临时值
            ans[i] = cnt;   // 记录i选择的最左边
            cnt--;          // 下一本书
        }
    }
    ans[k + 1] = m + 1;
    F(k) cout << ans[i] << " " << ans[i + 1] - 1 << endl;
    return 0;
}