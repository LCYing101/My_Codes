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
string s;
int b[maxn][50];
/* 定义全局变量 */
void solve()
{
    int n, q;
    int bat1[30], bat2[30];
    cin >> n >> q;
    F(n)
    {
        cin >> s;
        for (auto k : s)
            b[i][k - 'a']++;
    }
    int op, x, y;
    F(q)
    {
        cin >> op >> x >> y;
        if (op == 1)
        {
            for (int j = 0; j < 26; ++j)
                b[y][j] += b[x][j];
        }
        else
        {
            bool ans = true;
            for (int j = 0; j < 26; ++j)
                if (b[x][j] != b[y][j])
                    ans = false;
            cout << (ans ? "Yes" : "No");
            cout << endl;
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}