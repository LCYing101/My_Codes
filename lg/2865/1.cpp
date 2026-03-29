#include <iostream> // 标准输入输出流
#include <iomanip> // 格式化输入输出
#include <fstream> // 文件输入输出
#include <sstream> // 字符串流
#include <string> // 字符串类
#include <vector> // 动态数组容器
#include <map> // 映射容器
#include <set> // 集合容器
#include <queue> // 队列容器
#include <stack> // 栈容器
#include <algorithm> // 通用算法（如排序、查找）
#include <functional>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<ll, ll> P;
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
/* 定义全局变量 */
void solve()
{
    int n, r;
    cin >> n >> r;
    vector<vector<P>> a(maxn + 1);
    vector<int> dis(maxn + 1, INF), dis2(maxn + 1, INF);
    int tu, tv, tw;
    F(r)
    {
        cin >> tu >> tv >> tw;
        a[tu].emplace_back(P(tv, tw));
        a[tv].emplace_back(P(tu,tw));
    }
    priority_queue<P, vector<P>, greater<P>> q;
    dis[1] = 0;
    q.push(P(dis[1], 1));
    while (!q.empty())
    {
        int from = q.top().second, dw = q.top().first;
        q.pop();
        if (dw > dis2[from]) // 比次短路还大 一定不会更新其他值 已经"过时"了
            continue;
        // 注意此时dw可能是最短路长度 也可能是次短路长度
        // 每次更新
        for (auto i : a[from])
        {
            int to = i.first, w = i.second;
            int d2 = dw + w;
            if (dis[to] > d2) // 更新最短路和次短路
            {
                swap(dis[to], d2); //更新最短路后 原最短路变成次短路
                // dis[to]^=d2,d2^=d2,dis[to]^=d2;
                q.push(P(dis[to], to));
            }
            if (dis2[to] > d2 && dis[to] < d2)
            {
                dis2[to] = d2;
                q.push(P(dis2[to], to));
            }
        }
    }
    cout << dis2[n] << endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}