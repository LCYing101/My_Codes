#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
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

const int maxn = 3e4 + 5;
int n, b[maxn], f[5][maxn], tr[maxn];
P a[maxn];
int lowbit(int x) { return x & (-x); }
int fa(int p) { return p + lowbit(p); }
int left(int p) { return p - lowbit(p); }
int pre_sum(int p) { return p == 0 ? 0 : (tr[p] + pre_sum(left(p))); }
void update(int p, int v)
{
    if (p <= n)
        tr[p] += v, update(fa(p), v);
}

/* 定义全局变量 */
void solve()
{
    cin >> n;
    F(n) cin >> a[i].first, a[i].second = i; // second记录原位置
    sort(a + 1, a + n + 1);                  // 下标对应离散化数值
    //离散化
    int crt = 0;
    F(n)
    {
        int &pos = a[i].second, &idx = i;
        if (idx > 1 && a[idx].first == a[idx - 1].first)
            b[pos] = crt;
        else
            b[pos] = ++crt;
    }
    //计算
    F(n)
    f[1][i] = 1;
    F3(i, 2, 3)
    {
        F(n)
        tr[i] = 0;
        F3(j, 1, n)
        {
            //顺序枚举j后更新 保证BIT计算前缀和时k<j
            //用b[j]作下标  保证计算前缀和时a[k]<a[j]
            f[i][j] = pre_sum(b[j] - 1);
            update(b[j], f[i - 1][j]);
        }
    }
    //统计答案
    int ans = 0;
    F3(i, 3, n)
    ans += f[3][i];
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}