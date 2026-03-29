#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int n;
/* 定义全局变量 */

int main(int argc, char **argv)
{
    cin >> n;
    ll ans;
    int m, temp;
    F(n)
    {
        ans = 0;
        cin >> m;
        for (int j = 1; j <= m; j++)
        {
            cin >> temp;
            if (temp == 0)
                ans += 1;
            else
                ans += temp;
        }
        cout << ans << endl;
    }
    return 0;
}