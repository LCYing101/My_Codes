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
int tt, n, a[2 * maxn];
/* 定义全局变量 */

int main(int argc, char **argv)
{
    cin >> tt;
    while (tt--)
    {
        cin >> n;
        for(int i=n;i>=1;i--) cout<<i<<" ";
        cout<<n<<" ";
        F(n-1) cout<<i<<" ";
        cout<<endl;
        // F(2 * n)
        // a[i] = 0;
        // a[1] = 1;
        // int la = n;
        // for (int i = 2; i + la <= 2 * n; i += 2)
        // {
        //     if (a[i] || a[i + la])
        //         break;
        //     a[i] = la;
        //     a[i + la] = la;
        //     la--;
        // }
        // int l = 2, r = 2 * n;
        // while (la > 1)
        // {
        //     if (a[l])
        //     {
        //         l++;
        //         continue;
        //     }
        //     if (l >= r)
        //         r = 2 * n;
        //     while ((r - l) % la || a[r])
        //     {
        //         r--;
        //     }
        //     a[l] = la;
        //     a[r] = la;
        //     la--;
        //     r--;
        //     l++;
        // }
        // F(2 * n)
        // if (!a[i])
        //     cout << "1 ";
        // else
        //     cout << a[i] << " ";
        // cout << endl;
    }
    return 0;
}