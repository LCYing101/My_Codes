#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
ll n, c, a[1000],tt,ans;
bool flag[1000];
/* 定义全局变量 */
int main(int argc, char **argv)
{
    cin >> tt;
    while (tt--)
    {
        //
        F(30) flag[i]=0;
        cin >> n >> c;
        F(n) cin >> a[i];
        sort(a + 1, a + n + 1);
        ans = n;
        //
        for (int i = 1; i <= n; i++) // 枚举第i次选垃圾
        {
            for (int j = n; j >= 1; j--) // flag1 = 已被扔
                if (a[j] <= c/pow(2, i - 1) && !flag[j])
                {
                    flag[j] = 1;
                    ans--;
                    break;
                }
        }
        cout << ans << endl;
    }
    return 0;
}