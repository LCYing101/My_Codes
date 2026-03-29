#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int tt, n, h[(int)2e5 + 5];
ll ans;
/* 定义全局变量 */
void sta(int a, int b)
{
    if (a == b)
    {
        ans += h[a];
        return;
    }
    if (h[a] <= 0)
    {
        h[a + 1]--;
        sta(a + 1, b);
        return;
    }
    for (int i = b; i >= a + 1; i--)
    {
        if (h[i] >= i - a)
        {
            ans += h[i - 1];
            h[i] -= i - a; // 打i-1 变成a~i-2 + i~b
            sta(a, i - 2);
            sta(i, b);
            return;
        }
    }
}

int main(int argc, char **argv)
{
    cin >> tt;
    while (tt--)
    {
        ans = 0;
        cin >> n;
        F(n) cin >> h[i];
        sta(1, n);
        // 从n到2检索
        cout << ans << endl;
    }
    return 0;
}