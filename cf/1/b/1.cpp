#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void to_abc(int c)
{
    if (c == 0)
        return;
    if (c % 26)
    {
        to_abc(c / 26);
        cout << (char)('A' + (c % 26 - 1));
    }
    else{
        to_abc((c-1)/26);
        cout << 'Z';
    }
}
void solve()
{
    string s;
    cin >> s;
    int pos = s.find("C");
    if (pos != string::npos && isdigit(s[pos - 1]))
    {
        // R..C.. -> CR
        // 1~pos-1 pos+1~s.size()-1
        int r = 0, c = 0;
        for (int i = 1; i < pos; i++)
            r = r * 10 + s[i] - '0';
        for (int i = pos + 1; i < s.size(); i++)
            c = c * 10 + s[i] - '0';
        to_abc(c);
        cout << r << endl;
    }
    else
    {
        // CR -> R..C..
        pos = 0;
        while (!isdigit(s[pos]))
            pos++;
        // 0 ~ pos-1 pos ~ s.size()-1
        int c = 0, r = 0;
        F3(i, 0, pos - 1)
        c = c * 26 + s[i] - 'A' + 1;
        F3(i, pos, s.size() - 1)
        r = r * 10 + s[i] - '0';
        cout << 'R' << r << 'C' << c << endl;
    }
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