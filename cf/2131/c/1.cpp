#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
ll s[200005], t[200005];
/* 定义全局变量 */

int main(int argc, char **argv)
{
    int tt, n, k;
    cin >> tt;
    while (tt--)
    {
        cin >> n >> k;
        F(n)
        {
            cin >> s[i];
            s[i] %= k;
            s[i] = min(s[i], k - s[i]);
        }
        F(n)
        {
            cin >> t[i];
            t[i] %= k;
            t[i] = min(t[i], k - t[i]);
        }
        sort(s + 1, s + n + 1);
        sort(t + 1, t + n + 1);
        bool y = 1;
        F(n)
        if (s[i] != t[i])
        {
            y = 0;
            break;
        }
        if (y)
            cout << "YES" << endl;
        else
            cout << "NO" << endl;
    }

    return 0;
}