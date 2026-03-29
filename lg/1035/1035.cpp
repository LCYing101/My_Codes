#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int n, k, ans;
double sum;
/* 定义全局变量 */

int main(int argc, char **argv)
{
    cin >> k;
    while (sum <= k)
    {
        ans++;
        sum += (double)1 / ans;
    }
    cout << ans << endl;
    return 0;
}