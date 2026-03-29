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
const int maxn = 3e5 + 5;
/* 定义全局变量 */
string s;
ll _max(ll a, ll b)
{
    return a > b ? a : b;
}
void solve()
{
    cin >> s;
    ll len = s.size();
    // cout << s << endl;
    if (len == 1)
    {
        cout << 1 << endl;
        return;
    }
    int cnt = 0, pos;
    F3(i, 0, len - 1)
    {
        if (s[i] == '*')
            cnt++, pos = i;
    }
    if (cnt >= 2)
    {
        cout << -1 << endl;
        return;
    }
    int l = 0, r = len - 1;
    if (cnt)
    {
        while (l < pos)
        {
            if (s[l] == '<')
                l++;
            else
                break;
        }
        while (r > pos)
        {
            if (s[r] == '>')
                r--;
            else
                break;
        }
        if (l == r)
        {
            cout << _max(pos + 1, len - pos) << endl;
            return;
        }
        else
        {
            cout << -1 << endl;
            return;
        }
    }
    else
    {
        while (l < len - 1)
        {
            if (s[l] == '<')
                l++;
            else
                break;
        }
        while (r > 0)
        {
            if (s[r] == '>')
                r--;
            else
                break;
        }
        if (l == len - 1 && s[len - 1] == '<')
        {
            cout << len << endl;
            return;
        }
        if (r == 0 && s[0] == '>')
        {
            cout << len << endl;
            return;
        }
        if (l > r)
        {
            cout << _max(r + 1, len - r - 1) << endl;
            return;
        }
        else
        {
            cout << -1 << endl;
            return;
        }
    }
}
signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        // getchar();
        solve();
    }
    return 0;
}