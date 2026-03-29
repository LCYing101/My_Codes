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

///////////////////////
const int maxn = 2e5 + 5;
string s0;
/* 定义全局变量 */
void f_solve()
{
    int n, a;
    cin >> n;
    F(n)
    {
        cin >> a;
        cout << (char)('a' + a - 1) << flush;
    }
}
void s_solve()
{
    cin >> s0;
    int len = s0.size();
    cout << len << endl << flush;
    F(len)
    cout << (int)(s0[i - 1] - 'a' + 1) << ' ' << flush;
    cout << endl << flush;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    string s;
    cin >> s;
    if (s == "first")
    {
        f_solve();
    }
    else
        s_solve();
    return 0;
}