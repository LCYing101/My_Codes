#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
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
int nxt[maxn], suf[maxn]; // suf是(数量
void solve()
{
    // 问题 找到第一个前缀和原串不同的下标i 且原串是)
    // 改为(后 我们可以通过预处理得到此时1~i未匹配的 ( 数量 pre[i-1]+1
    // 再由预处理得 i+1 ~ n 中)的数量suf[i+1] 是否 >= pre[i-1]+1
    // O(1)判断是否合法
    // 对每个合法子串 更新答案 ans = max(ans , i + pre[i-1] + 1)
    // 问题 i后面会扩展( 这里扩展的( 会不会跳过) ?
    // 答案 连续的)是等价的 无意义
    // Q 什么条件下可以扩展( 能扩展多少
    // 以上算法说明不好解决 更换视角 删除两个(中间的)达到构造子串的效果 同时维持(数量
    // 不合理 因为这武断地减少了删除部分)的情况 这是就是标答做法了
    int n;
    string s;
    cin >> n >> s;
    s = "#" + s;

    F(n + 1)
    suf[i] = nxt[i] = 0;
    rof(i, n, 1) suf[i] = suf[i + 1] + (s[i] == '(');
    rof(i, n, 1)
    {
        if (s[i] == '(')
            nxt[i] = i;
        else
            nxt[i] = nxt[i + 1];
    }

    int ans = -1;
    F3(i, 1, n)
    {
        if (s[i] == ')' && nxt[i]) // i ~ nxt[i]-1
        {
            int dt = nxt[i] - i;
            if (suf[nxt[i] + 1] >= dt)
                ans = max(ans, n - 2 * dt);
        }
    }
    cout << ans << endl;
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