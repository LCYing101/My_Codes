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
const int maxn = 2e5 + 5;
int cnt[maxn], a[maxn];
/* 定义全局变量 */
void solve()
{
    memset(cnt,0,sizeof(cnt));
    int n, k;
    cin >> n >> k;
    F(n)
    {
        cin >> a[i];
        cnt[a[i]]++;
    }
    int x = -1;
    F(n)
    {
        if (!cnt[i])
        {
            x = i;
            break;
        }
    }
    if (x == -1)
    {
        F(k) cout << a[(i+2)%3+1] << " ";
        cout << endl;
        return;
    }
    int y = -1;
    F(n)
    {
        if (i != x && i != a[n])
        {
            y = i;
            break;
        }
    }
    vector<int> v = {x, y, a[n]};
    F3(i,0,k-1) cout << v[i % 3] << ' ';
    cout << endl;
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