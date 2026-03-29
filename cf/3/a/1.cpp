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
void solve()
{
    string s1, s2;
    cin >> s1 >> s2;
    int x[3], y[3];
    x[1] = s1[0] - 'a' + 1, y[1] = s1[1] - '0';
    x[2] = s2[0] - 'a' + 1, y[2] = s2[1] - '0';
    cout << max(abs(x[1] - x[2]), abs(y[1] - y[2])) << endl;
    while (x[1] < x[2] && y[1] < y[2])
        cout << "RU\n", x[1]++, y[1]++;
    while (x[1] < x[2] && y[1] > y[2])
        cout << "RD\n", x[1]++, y[1]--;
    while (x[1] > x[2] && y[1] < y[2])
        cout << "LU\n", x[1]--, y[1]++;
    while (x[1] > x[2] && y[1] > y[2])
        cout << "LD\n", x[1]--, y[1]--;
    while (x[1] < x[2])
        cout << "R\n", x[1]++;
    while (x[1] > x[2])
        cout << "L\n", x[1]--;
    while (y[1] > y[2])
        cout << "D\n", y[1]--;
    while (y[1] < y[2])
        cout << "U\n", y[1]++;
    // s1.clear(),s2.clear();
    return;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}