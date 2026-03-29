#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////

/* 定义全局变量 */

int main(int argc, char **argv)
{
    int u, v, ans = 0, max = 8;
    F(7)
    {
        cin >> u >> v;
        if (u + v > max)
        {
            max = u + v;
            ans = i;
        }
    }
    cout << ans << endl;
    return 0;
}