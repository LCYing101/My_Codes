#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int tt, n, a[50], pre[50];
/* 定义全局变量 */

int main(int argc, char **argv)
{
    cin >> tt;
    while (tt--)
    {
        int s1 = 0, s2 = 0, s3 = 0;
        cin >> n;
        F(n)
        {
            cin >> a[i];
            a[i] %= 3;
        }
        F3(i, 1, n)
        {
            pre[i] = (pre[i - 1] + a[i]) % 3;
        }
        bool flag = 0;
        F(n - 2)
        { // 前i位
            s1 = pre[i];
            F3(j, i + 1, n)
            {
                s2 = pre[j] - pre[i]+3;
                s2%=3;
                s3 = pre[n] - pre[j]+3;
                s3%=3;
                if ((s1 == s2 && s2 == s3) || (s1 != s2 && s1 != s3 && s2 != s3))
                {
                    flag = 1;
                    cout << i << " " << j << endl;
                    break;
                }
            }
            if (flag)
                break;
        }
        if(!flag)
        cout<<"0 0"<<endl;
    }
    return 0;
}