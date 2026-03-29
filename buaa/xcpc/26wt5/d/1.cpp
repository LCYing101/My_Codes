#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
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
void solve()
{
    int n, p;
    string s;
    cin >> n >> p >> s;
    string t = s;
    char maxc = 'a' + p - 1;
    bool found = false;
    if (p < 3)
    {
        if (p == 1)
        {
            cout << "NO\n";
            return;
        }
        if (p == 2)
        {
            if (s == "a")
                cout << "b\n";
            else if (s == "ab")
                cout << "ba\n";
            else
                cout << "NO\n";
            return;
        }
    }
    for (int pos = n - 1; pos >= 0; pos--)
    {
        char c1 = (pos >= 1 ? t[pos - 1] : '*'), c2 = (pos >= 2 ? t[pos - 2] : '*');
        char curr = t[pos], chosen = '*';
        for (char c = curr + 1; c <= maxc; c++)
        {
            if (c != c1 && c != c2)
            {
                chosen = c;
                break;
            }
        }

        if (chosen != '*')
        {
            // 找到
            t[pos] = chosen;
            for (int j = pos + 1; j < n; j++)
            {
                char av1 = t[j - 1], av2 = (j >= 2 ? t[j - 2] : '*');
                char ch = 'a';
                while (ch <= maxc && (ch == av1 || ch == av2))
                    ch++;
                t[j] = ch;
            }
            found = true;
            break;
        }
    }

    if (found)
        cout << t << endl;
    else
        cout << "NO" << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}