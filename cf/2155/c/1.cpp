#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define INF 2147483647
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 1e5 + 5;
int a[maxn], pre[maxn];
bool l[maxn];
/* 定义全局变量 */
void solve()
{
    int n, ans = 0, diff = 0;
    cin >> n;
    F(n)
    {
        cin >> a[i];
        if (i >= 2) diff=max(diff,abs(a[i] - a[i-1]));
    }
    if(diff >= 2){
        cout << 0 << endl;
        return ;
    } 
    F3(i, 0, 1)
    { // 0 left  ; 1 right
        memset(pre, 0, sizeof(pre));
        l[1] = i;
        if (l[1])
            pre[1]++, pre[n + 1]--;
        else
            pre[1]++, pre[2]--;
        F3(j, 2, n)
        {
            if (a[j] == a[j - 1])
            {
                l[j] = !l[j - 1];
                if (l[j])
                    pre[j]++, pre[n + 1]--;
                else
                    pre[1]++, pre[j + 1]--;
            }
            else
            {
                l[j] = l[j - 1];
                if (l[j])
                    pre[j]++, pre[n + 1]--;
                else
                    pre[1]++, pre[j + 1]--;
            }
        }
        int temp = 0;
        bool flag = 0;
        F(n)
        {
            temp += pre[i];
            if (temp != a[i])
            {
                flag = 1;
                break;
            }
        }
        if (!flag)
            ans++;
    }
    cout << ans << endl;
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