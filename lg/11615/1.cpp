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
#define INF 2147483647
#define eps 1e-9
#define int long long
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 21, stdin), p1 == p2) ? EOF : *p1++)
inline unsigned long long rd()
{ // 读入一个 64 位无符号整数
    unsigned long long x = 0;
    char ch = gc();
    while (!isdigit(ch))
        ch = gc();
    while (isdigit(ch))
        x = x * 10 + (ch ^ 48), ch = gc();
    return x;
}
///////////////////////
const int maxn = 1e6 + 5;
/* 定义全局变量 */
char buf[1 << 23], *p1 = buf, *p2 = buf;

unordered_map<ull, ull> m;
signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int n = rd();
    ull x, y, ans = 0;
    F(n)
    {
        x = rd(), y = rd();
        ans += i * m[x];
        m[x] = y;
    }
    cout << ans << '\n';
    return 0;
}