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
bool s[5];
int dx[] = {0, 0, 1, 1}, dy[] = {0, 1, 0, 1};
/* 定义全局变量 */
void mem()
{
    F(4)
    s[i] = false;
}
void solve()
{
    int m[20][20];
    F3(i, 1, 4)
    {
        F3(j, 1, 4)
        {
            cin >> m[i][j];
        }
    }
    F3(i, 1, 4)
    {
        mem();
        F3(j, 1, 4)
        {
            if (s[m[i][j]])
            {
                cout << "NO\n";
                return;
            }
            s[m[i][j]] = 1;
        }
    }
    F3(j, 1, 4)
    {
        mem();
        F3(i, 1, 4)
        {
            if (s[m[i][j]])
            {
                cout << "NO\n";
                return;
            }
            s[m[i][j]] = 1;
        }
    }

    for (int i = 1; i <= 3; i += 2)
    {
        for (int j = 1; j <= 3; j += 2)
        {
            mem();
            F3(k, 0, 3)
            {
                if (s[m[i + dx[k]][j + dy[k]]])
                {
                    cout << "NO\n";
                    return;
                }
                s[m[i + dx[k]][j + dy[k]]] = 1;
            }
        }
    }

    cout << "YES\n";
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