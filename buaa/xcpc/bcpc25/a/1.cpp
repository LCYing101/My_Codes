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
const int maxn = 1e5 + 5;
int freq[maxn];
/* 定义全局变量 */
void solve()
{
    int n, m, x, tmp;
    cin >> n >> m;
    F(n)
    {
        cin >> x;
        F(x)
        {
            cin >> tmp;
            freq[tmp]++;
        }
    }
    int ans = 0;
    F(m){
        if(freq[i])
        ans += freq[i]*(freq[i]-1)/2;
    }
    cout << ans+n << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}