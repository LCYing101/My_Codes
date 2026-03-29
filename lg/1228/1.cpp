#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v) z
#define endl '\n'
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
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
int k, x, y;
// x, y: 当前处理区域左上角的坐标
// px, py: 公主（不能被覆盖的格子）的坐标
// len: 当前处理区域的边长
void solve(int x, int y, int px, int py, int len) {
    // 递归边界：区域缩小到 1x1 时无需铺地毯，直接返回
    if (len == 1) return;
    
    int mid = len / 2;
    int cx = x + mid;     // 当前区域中心点的行坐标（下半部分起点）
    int cy = y + mid;     // 当前区域中心点的列坐标（右半部分起点）
    
    // 情况 1：公主在左上角区域
    if (px < cx && py < cy) {
        // 在中心位置放置第 1 种地毯（缺左上角），拐角位于右下角
        cout << cx << " " << cy << " 1\n";
        // 递归处理四个子区域，对于没有公主的区域，将中心地毯覆盖的格子作为新的特殊方格传入
        solve(x, y, px, py, mid);                               // 左上角
        solve(x, cy, cx - 1, cy, mid);                          // 右上角（被盖住的是左下角）
        solve(cx, y, cx, cy - 1, mid);                          // 左下角（被盖住的是右上角）
        solve(cx, cy, cx, cy, mid);                             // 右下角（被盖住的是左上角）
    }
    // 情况 2：公主在右上角区域
    else if (px < cx && py >= cy) {
        // 在中心位置放置第 2 种地毯（缺右上角），拐角位于左下角
        cout << cx << " " << cy - 1 << " 2\n";
        solve(x, y, cx - 1, cy - 1, mid);
        solve(x, cy, px, py, mid);
        solve(cx, y, cx, cy - 1, mid);
        solve(cx, cy, cx, cy, mid);
    }
    // 情况 3：公主在左下角区域
    else if (px >= cx && py < cy) {
        // 在中心位置放置第 3 种地毯（缺左下角），拐角位于右上角
        cout << cx - 1 << " " << cy << " 3\n";
        solve(x, y, cx - 1, cy - 1, mid);
        solve(x, cy, cx - 1, cy, mid);
        solve(cx, y, px, py, mid);
        solve(cx, cy, cx, cy, mid);
    }
    // 情况 4：公主在右下角区域
    else {
        // 在中心位置放置第 4 种地毯（缺右下角），拐角位于左上角
        cout << cx - 1 << " " << cy - 1 << " 4\n";
        solve(x, y, cx - 1, cy - 1, mid);
        solve(x, cy, cx - 1, cy, mid);
        solve(cx, y, cx, cy - 1, mid);
        solve(cx, cy, px, py, mid);
    }
}
void solve()
{
    cin >> k >> x >> y;
    solve(1,1,x,y,1<<k);
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}