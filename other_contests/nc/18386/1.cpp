#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5; 
int ch[50], cnt;
/* 定义全局变量 */
void solve()
{
    string s;
    cin >> s;
    int l = 0, n = s.size(), ans = INF;
    F3(r, 0, n - 1)
    {
        if (!ch[s[r] - 'a' + 1])
            cnt++;
        ch[s[r] - 'a' + 1]++;
        while (ch[s[l] - 'a' + 1] > 1)
            ch[s[l] - 'a' + 1]--, l++;
        if (cnt == 'z' - 'a' + 1)
            ans = min(ans, r - l + 1);
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}