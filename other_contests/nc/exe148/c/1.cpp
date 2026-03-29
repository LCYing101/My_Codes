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
int p[maxn], id[maxn], d[maxn], pos[maxn];
bool vis[maxn];
/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    F(n) cin >> p[i];
    F(n) cin >> id[i];
    F(n) cin >> d[i];
    // 模拟破坏顺序 x = id[i] 破坏p[x] 用d[x]修复可能影响
    // p[i]=d[x] i = pos[d[x]]
    F(n)
    pos[p[i]] = i; // 反函数
    int cnt = 0;
    F3(i, 1, n)
    {
        int x = id[i];
        while (!vis[x] && cnt <= n)
        {
            // vis[i]
            // p id d
            cnt++;
            vis[x] = 1;//vis记录修复路径
            x = pos[d[x]];
        }
        cout << cnt << ' ';
    }
    cout << '\n';
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}