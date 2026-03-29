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

const int maxn = 2e5 + 5, maxa = 1e6 + 5;

/* 定义全局变量 */
std::vector<int> removeDuplicates(const std::vector<int> &input)
{
    std::vector<int> result;
    std::unordered_set<int> seen; // 用于记录已经出现过的元素

    for (int num : input)
    {
        // 如果 set 中找不到该元素，说明是第一次出现
        if (seen.find(num) == seen.end())
        {
            result.push_back(num); // 存入结果
            seen.insert(num);      // 标记为已出现
        }
    }
    return result;
}
void solve()
{
    int n;
    cin >> n;
    VI flag(maxa, 0), num(n), ans;
    VVI que(n);
    F3(i, 0, n - 1)
    {
        cin >> num[i];
        que[i].resize(num[i]);
        for (auto &tmp : que[i])
            cin >> tmp, flag[tmp] = 0;
        VI v_tmp ;
        reverse(que[i].begin(), que[i].end());
        for(auto &j : que[i])
        {
            if(flag[j]) continue;
            v_tmp.emplace_back(j),flag[j] = 1;
        }
        que[i] = v_tmp,num[i] = que[i].size();
        for(auto &tmp : v_tmp) flag[tmp] = 0;
        v_tmp.clear();
        // 倒序排列！
    }
    VI pos(n);
    vector<bool> used_que(n); // 已经用过的序列标记
    F3(i, 0, n - 1)
    {
        // 每轮确定一个序列
        // 枚举序列 每次一个有效数
        fill(pos.begin(), pos.end(), -1);
        int cnt = INF, id = -1; // cnt 相同前缀的序列数 id 有继承保证
        while (cnt > 1) // 直到唯一确定 如果相同会比到虚位 cnt=0
        {
            cnt = 0;
            int _min = INF;
            F3(j, 0, n - 1)
            {
                if (used_que[j])
                    continue;
                do
                    pos[j]++; // 强制比较下一位
                while (pos[j] < num[j] && flag[que[j][pos[j]]]); // 过滤无效数
                if (pos[j] >= num[j])
                {
                    used_que[j] = 1;
                    continue;
                }
                if (que[j][pos[j]] < _min)
                    _min = que[j][pos[j]], cnt = 1, id = j;
                else if (que[j][pos[j]] == _min)
                    cnt++;
            }
        }
        // 结算
        if (id == -1)
            break;
        used_que[id] = 1;
        for (auto &tmp : que[id])
        {
            if (flag[tmp])
                continue;
            flag[tmp] = 1;
            ans.emplace_back(tmp);
        }
    }

    for (auto &ele : ans)
        cout << ele << ' ';
    cout << endl;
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