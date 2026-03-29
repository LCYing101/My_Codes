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
int tt, n;
string a;
/* 定义全局变量 */
void solve()
{
    cin >> n;
    cin >> a;
    bool ok = 1;
    bool curr = (a[0] == '1');
    int cnt = 0; // 重点抓住连续的 1 0
    F3(i, 0, n - 1)
    {
        if (a[i] == '0')
            cnt++;
        if (i == 0) // 注意越界
            continue;
        if (a[i] == a[i - 1] && a[i] == '0')
        {
            curr = 0; // cnt 不更新
        }
        if (a[i] == a[i - 1] && a[i] == '1')
        {
            if (curr && cnt % 2)
            {
                ok = false;
                break;
            }
            curr = true;
            cnt = 0;
        }
    }
    if (curr && cnt % 2 && a[n - 1] == '1') //  补一次结算
        ok = false;
    cout << (ok ? "YES" : "NO") << endl;
    // 相邻的1 是分块的墙 墙之间 10(_______)01
    // 10串中有odd个0不行
    // 考虑DP deal with 1: 3种状态：可搭1 可搭2 必搭
}
int main(int argc, char **argv)
{
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}