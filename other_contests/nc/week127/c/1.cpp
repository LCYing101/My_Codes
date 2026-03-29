#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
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

/* 定义全局变量 */
void output(const string s)
{
    if (s[0] != '0')
        cout << s[0];
    F3(i, 1, s.size() - 1)
    cout << s[i];
    cout << '\n';
}
void solve()
{
    string s;
    cin >> s;
    s = "0" + s;
    for (int i = 1; i < s.size(); i++)
    {
        if (s[i] >= '5' && s[i] <= '9')
        {
            // 0 ~ i-1
            int crt = i - 1;
            while (s[crt] == '9')
            {
                s[crt--] = '0';
            }
            s[crt]++;
            F3(j,i,s.size()-1){
                s[j] = '0';
            }
            output(s);
            return ;
        }
    }
    F3(i, 1, s.size() - 2)
    {
        cout << s[i];
    }
    cout << 0 << '\n';
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}