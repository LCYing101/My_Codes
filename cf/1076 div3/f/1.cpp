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

struct Point
{
    int x, y;
};
bool cmp(const Point &a, const Point &b)
{
    if (a.x != b.x)
        return a.x < b.x;
    return a.y < b.y;
}

void solve()
{
    int n, Ax, Ay, Bx, By;
    cin >> n >> Ax >> Ay >> Bx >> By;

    vector<Point> pt(n);
    for (int i = 0; i < n; ++i)
        cin >> pt[i].x;
    for (int i = 0; i < n; ++i)
        cin >> pt[i].y;
    sort(pt.begin(), pt.end(), cmp);
    vector<pair<int, pair<int, int>>> cols;
    int curr_x = pt[0].x,min_y = pt[0].y,max_y = pt[0].y;
    for (int i = 1; i < n; ++i)
    {
        if (pt[i].x == curr_x)
        {
            min_y = min(min_y, pt[i].y);
            max_y = max(max_y, pt[i].y);
        }
        else
        {
            cols.push_back({curr_x, {min_y, max_y}});
            curr_x = pt[i].x;
            min_y = pt[i].y;
            max_y = pt[i].y;
        }
    }
    cols.push_back({curr_x, {min_y, max_y}});
    // prev_min_y, prev_max_y 记录上一列（或起点）结束时的两个可能位置
    // dp_min, dp_max 记录到达上述两个位置时的最小累积 Y 距离
    int prev_min_y = Ay,prev_max_y = Ay,dp_min = 0,dp_max = 0;
    for (const auto &col : cols)
    {
        int cur_min = col.second.first;
        int cur_max = col.second.second;
        long long seg_len = cur_max - cur_min; // 当前列内部必须走的垂直距离

        // 计算当前列结束在 min 处的最小代价
        // 逻辑：必须先到 cur_max，再下行到 cur_min
        long long from_prev_min_to_min = dp_min + abs(prev_min_y - cur_max) + seg_len;
        long long from_prev_max_to_min = dp_max + abs(prev_max_y - cur_max) + seg_len;
        long long next_dp_min = min(from_prev_min_to_min, from_prev_max_to_min);

        // 计算当前列结束在 max 处的最小代价
        // 逻辑：必须先到 cur_min，再上行到 cur_max
        long long from_prev_min_to_max = dp_min + abs(prev_min_y - cur_min) + seg_len;
        long long from_prev_max_to_max = dp_max + abs(prev_max_y - cur_min) + seg_len;
        long long next_dp_max = min(from_prev_min_to_max, from_prev_max_to_max);

        // 更新状态
        dp_min = next_dp_min;
        dp_max = next_dp_max;
        prev_min_y = cur_min;
        prev_max_y = cur_max;
    }
    long long final_y_cost = min(dp_min + abs(prev_min_y - By), dp_max + abs(prev_max_y - By));
    long long total_time = final_y_cost + (Bx - Ax);
    cout << total_time << "\n";
}

signed main()
{
    // 优化 I/O 速度
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t)
    {
        while (t--)
        {
            solve();
        }
    }
    return 0;
}