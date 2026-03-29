#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int tt;
/* 定义全局变量 */

int main(int argc, char **argv)
{
    int n, m, x, y;
    cin >> tt;
    while (tt--)
    {
        cin >> n >> m >> x >> y;
        F(n+m) cin >>x;
        cout<< n+m <<endl;
    }
    return 0;
}