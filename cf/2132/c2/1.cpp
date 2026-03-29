#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int t, n, m, san[50], k;
ll ans, cnt;
/* 定义全局变量 */
ll _pow(int x, int y)
{
    ll temp = 1;
    F(y)
    temp *= x;
    return temp;
}
int main(int argc, char **argv)
{
    cin >> t;
    while (t--)
    {
        ans = 0;
        cnt = 0;
        int num = 0;
        cin >> n >> k;
        m = n;
        while (m != 0)
        {
            num++;
            san[num] = m % 3;
            m /= 3;
            cnt += san[num];
        }

        if (cnt > k)
        {
            cout << -1 << endl;
            continue;
        }

        if (num >= 2)
            for (int i = num; i >= 2; i--)
            {
                if (cnt + 2 > k)
                    break;
                if (k - cnt - 2 * san[i] >= 0)
                {
                    cnt += 2 * san[i];
                    san[i - 1] += 3 * san[i];
                    san[i] = 0;
                    num--;
                }
                else {
                    int tt=(k-cnt)/2;
                    cnt+=2*tt;
                    san[i-1]+=3*tt;
                    san[i]-=tt;
                    break;
                }
            }
        F3(i, 1, num)
            ans += (_pow(3, i) + (i - 1) * _pow(3, i - 2)) * san[i];
        cout << ans << endl;
    }
    return 0;
}