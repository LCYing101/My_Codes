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
int tt, n, m;
ll ans;
// int a[maxn], b[maxn];
/* 定义全局变量 */

int main(int argc, char **argv)
{
    int a, b;
    cin >> tt;
    while (tt--)
    {
        ans = 0;
        cin >> n >> m;
        bool crt = 0;
        int tm = 0;
        F(n)
        {
            cin >> a >> b;
            if (crt == b)
            {
                ans += (a - tm) / 2 * 2;
            }
            else
            {
                int temp=a-tm;
                if(temp% 2 == 0) temp--;
                ans+=temp;
                crt=!crt;
            }
            tm = a;
        }
        if(tm != m) ans+=m-tm;
        cout<<ans<<endl;
    }
    return 0;
}