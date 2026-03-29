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
int n, k, a[maxn], bat[maxn], pre[maxn];
/* 定义全局变量 */
void solve()
{
    memset(bat, 0, sizeof(bat));
    int mex;
    cin >> n >> k;
    F(n)
    {
        cin >> a[i];
        bat[a[i]]++;
    }
    sort(a + 1, a + n + 1);
    // for (int i = a[1]; i <= a[n]; i++)
    // {
    //     if (i == 0)
    //         pre[i] = bat[i];
    //     else
    //         pre[i] = pre[i - 1] + bat[i];
    // }
    if (a[1] != 0)
        mex = 0;
    else
        F3(i, 2, n)
        {
            if (a[i] - a[i - 1] > 1)
            {
                mex = a[i - 1] + 1;
                break;
            }
            if (i == n && a[n] < n)
                mex = a[n] + 1;
            else if (i == n && a[n] == n)
            {
                cout << 1 << endl;
                return;
            }
        }
    // else if(a[i] == a[i-1]) cnt++;
    if (mex == k)
    {
        cout << 0 << endl;
        return;
    }
    else if (mex < k)
    {
        int cnt = 0;
        for (int i = mex; i <= k - 1; i++)
        {
            if (bat[i] == 0)
                cnt++;
        }
        cout << max(bat[k], cnt) << endl;
        // cout << max(cnt, bat[k]) << endl;
    }
    else if (mex > k)
    {
        cout << bat[k] << endl;
    }
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}