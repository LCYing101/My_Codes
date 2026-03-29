// 知识点:DP
/*
By:Luckyblock
*/
#include <vector>
#include <cstdio>
#include <ctype.h>
#include <cstring>
#include <algorithm>
#define ll long long
const int kMaxn = 3e4 + 5e3;
const int kInf = 1e9 + 2077;
//=============================================================
int n, lth, b[kMaxn];
int minn[kMaxn], f[kMaxn];
ll g[kMaxn], pre[kMaxn], suf[kMaxn];
// minn[i]: 长度为i 的最长不下降的最小结尾
// f[i]: 以i结尾最长不下降长度
// g[i] 最后一位是 b_i 时单调不降的代价
std ::vector<int> end[kMaxn]; // 记录长度为 i 的最长不降子序列的结尾。
//=============================================================
inline int read()
{
    int f = 1, w = 0;
    char ch = getchar();
    for (; !isdigit(ch); ch = getchar())
        if (ch == '-')
            f = -1;
    for (; isdigit(ch); ch = getchar())
        w = (w << 3) + (w << 1) + (ch ^ '0');
    return f * w;
}
//=============================================================
int main()
{
    n = read();
    for (int i = 1; i <= n; ++i)
        b[i] = read() - i;
    b[0] = -kInf, b[n + 1] = kInf; // 边界

    for (int i = 1; i <= n + 1; ++i)
    { // 到n + 1
        int l = 0, r = lth;
        while (l < r)
        {
            int mid = (l + r + 1) >> 1;
            if (minn[mid] <= b[i])
                l = mid;
            else
                r = mid - 1;
        }
        if (l == lth)
            ++lth;
        f[i] = l + 1;
        minn[l + 1] = b[i];
        end[f[i]].push_back(i); // 记录长度为 f_i 的最长不降子序列的结尾
    }

    end[0].push_back(0);
    memset(g, 20, sizeof(g));
    g[0] = 0;
    for (int i = 1; i <= n + 1; ++i)
    {
        for (int j = 0, size = end[f[i] - 1].size(); j < size; ++j)
        {
            int from = end[f[i] - 1][j];
            if (from > i || b[from] > b[i])
                continue;               // 合法性判断
            pre[from] = suf[i - 1] = 0; // 注意边界
            for (int k = from + 1; k <= i - 1; ++k)
            {
                pre[k] = pre[k - 1] + abs(b[k] - b[from]);
            }
            for (int k = i - 2; k >= from; --k)
            {
                suf[k] = suf[k + 1] + abs(b[k + 1] - b[i]);
            }
            for (int k = from; k <= i - 1; ++k)
            { // g[from]转移
                g[i] = std ::min(g[i], g[from] + pre[k] + suf[k]);
            }
        }
    }
    printf("%d\n%lld\n", n - lth + 1, g[n + 1]);
    return 0;
}
