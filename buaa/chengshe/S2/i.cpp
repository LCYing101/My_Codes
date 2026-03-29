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
const int maxn = 2e5 + 5;
/* 定义全局变量 */
string s;
void solve()
{
    ll cnt = 0;
    cin >> s;
    int len = s.size();
    // cout << len << endl;
    F3(i, 0, len - 1)
    {
        bool flag = 0;
        F3(j, i + 1, len - 1)
        {
            if (s[i] > s[j])
            {
                cnt++;
                // cout << i << ' ' << j << endl;
            }
            else if (s[i] == s[j])
            {
                int l = i + 1, r = j - 1;
                while (l < r)
                {
                    if (s[l] < s[r])
                        break;
                    else if (s[l] > s[r])
                    {
                        // cout << i << ' ' << j << endl;
                        cnt++;
                        break;
                    }
                    l++, r--;
                }
            }
        }
    }
    cout << cnt << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();

    return 0;
}