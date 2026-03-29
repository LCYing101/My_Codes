#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
bool l[105][105];
int n, m, k;
P h[30], y[30];
/* 定义全局变量 */
void init()
{
    cin >> n >> m >> k;
    F(m) cin >> h[i].first >> h[i].second;
    F(k) cin >> y[i].first >> y[i].second;
}
int abs(int a) { return a > 0 ? a : -a; }
int main(int argc, char **argv)
{
    init();
    // 火把
    F(m)
    {
        for (int j = 1; j <= n; j++)
            for (int u = 1; u <= n; u++)
                if (abs(j - h[i].first) + abs(u - h[i].second) <= 2)
                    l[j][u] = 1;
    }
    // 萤石
    F(k)
    for (int j = 1; j <= n; j++)
        for (int u = 1; u <= n; u++)
            if (abs(j - y[i].first) <= 2 && abs(u - y[i].second) <= 2)
                l[j][u] = 1;
    //output
    int ans = 0;
    for (int j = 1; j <= n; j++)
        for (int u = 1; u <= n; u++)
            if (l[j][u] == 0)
                ans++;
    cout << ans << endl;
    return 0;
}