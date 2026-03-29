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
int tt, n, a[maxn];
/* 定义全局变量 */

int main(int argc, char **argv)
{
    cin >> tt;
    while (tt--)
    {
        priority_queue<int,vector<int>,less<int>> dd;
        ll ans = 0;
        int odd = 0;
        cin >> n;
        F(n)
        {
            cin >> a[i];
            if (a[i] % 2 == 1)
            {
                odd++;
                dd.push(a[i]);
            }
            else
                ans += a[i];
        }
        if (odd == 0)
        {
            cout << 0 << endl;
            continue;
        }
        else
        {
            F(odd/2) {ans+=dd.top();dd.pop();}
            if(odd%2 == 1) ans+=dd.top();
        }
        cout<<ans<<endl;
    }
    return 0;
}