#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 1e6 + 5;
int a[maxn];
/* 定义全局变量 */
void solve()
{
    int n, k;
    cin >> n >> k;
    F(n) cin >> a[i];
    deque<P> qmax, qmin;
    F3(i, 1, n) // n-k+1 ~ n
    {
        while (!qmin.empty() && qmin.back().first >= a[i])
            qmin.pop_back();
        qmin.push_back(make_pair(a[i], i));
        while (!qmin.empty() && qmin.front().second < i - k + 1)
            qmin.pop_front();
        if (i >= k)
        {
            cout << qmin.front().first << ' ';
        }
    }
    cout << endl;
    F3(i, 1, n) // n-k+1 ~ n
    {
        while (!qmax.empty() && qmax.back().first <= a[i])
            qmax.pop_back();
        qmax.push_back(make_pair(a[i], i));
        while (!qmax.empty() && qmax.front().second < i - k + 1)
            qmax.pop_front();
        if (i >= k)
        {
            cout << qmax.front().first << ' ';
        }
    }
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}