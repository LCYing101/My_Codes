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
const int maxn = 5e5 + 5;
int n, m, b[maxn], a[maxn];
/* 定义全局变量 */
int lowbit(int x) { return x & (-x); }
int fa(int p) { return p + lowbit(p); }
int left(int p) { return p - lowbit(p); }
int pre_sum(int p) { return p == 0 ? 0 : (b[p] + pre_sum(p - lowbit(p))); }
void update(int p, int v){if (p <= n) b[p] += v, update(fa(p), v);}
void solve()
{
    cin >> n >> m;
    int tmp;
    F(n)
    {
        cin >> a[i];
        update(i, a[i] - a[i - 1]);
    }
    int op, x, y,k;
    F(m)
    {
        cin >> op >> x;
        if (op == 1)
        {
            cin >> y >> k;
            update(x,k),update(y+1,-k);
        }
        else
        {
            cout << pre_sum(x) << endl;
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}