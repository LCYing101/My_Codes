//双指针好题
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
ll tt, n, k, a[maxn], cnt[maxn], ct[maxn], res;

/* 定义全局变量 */

int main(int argc, char **argv)
{
    cin >> tt;
    while (tt--)
    {
        res = 0;
        memset(cnt, 0, sizeof(cnt));
        memset(ct, 0, sizeof(ct));
        cin >> n >> k;
        F(n)
        {
            cin >> a[i];
            cnt[a[i]]++;
        }
        bool flag = 0;
        F3(i,1,n)
        {
            if (cnt[i] % k)
            {
                cout << 0 << endl;
                flag = 1;
                break;
            }
            else
                cnt[i] /= k;
        }
        if (flag)
            continue;
        for (int l = 1, r = 1; r >= l and r <= n ; r++)
        {
            ct[a[r]]++;
            while (ct[a[r]] > cnt[a[r]])
            {
                ct[a[l]]--;
                l++;
            }
            res += (r - l + 1);
        }
        cout << res << endl;
    }
    return 0;
}