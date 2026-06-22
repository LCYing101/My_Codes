#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v)
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 21474836470000
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
int max_dis = -1, idx = -1;
void dfs(VVP &a, int u, int fa, int dis)
{
    // 从u开始dfs
    if (dis > max_dis)
    {
        max_dis = dis, idx = u;
    }
    for (auto pair : a[u])
    {
        int &v = pair.first, &w = pair.second;
        if (v == fa)
            continue;
        dfs(a, v, u, dis + w);
    }
}
void solve()
{
    int n, m;
    cin >> n >> m;
    VVP a(n + 1);
    int t1, t2, w;
    F(m)
    {
        cin >> t1 >> t2 >> w;
        a[t1].push_back({t2, w}), a[t2].push_back({t1, w});
    }
    dfs(a, 1, 0, 0);
    int max_1 = max_dis, idx_1 = idx;
    max_dis = idx = -1;
    dfs(a, idx_1, 0, 0);
    int max_2 = max_dis, idx_2 = idx;
    // idx_1 -> idx_2是树的直径 长度为max_2
    // 贪心地 把BC放在直径的两端 如何确定A的位置呢?
    // ans = max(min(dis_1[k],dis_1[k])+max_2,ans);
    // dijkstra跑dis_1 dis_2
    VI dis_1(n + 1, INF), dis_2(n + 1, INF);
    vector<bool> flag(n + 1, 0);
    priority_queue<P, vector<P>, greater<P>> pq;

    dis_1[idx_1] = 0, pq.push({0, idx_1});
    while (!pq.empty())
    {
        int curr_dis = pq.top().first, u = pq.top().second;
        pq.pop();
        flag[u] = 1;
        for (auto &pair : a[u])
        {
            int &v = pair.first, &w = pair.second;
            if (flag[v])
                continue;
            if (dis_1[v] > dis_1[u] + w)
            {
                dis_1[v] = dis_1[u] + w;
                pq.push({dis_1[v], v});
            }
        }
    }

    fill(flag.begin(), flag.end(), 0);
    dis_2[idx_2] = 0, pq.push({0, idx_2});
    while (!pq.empty())
    {
        int curr_dis = pq.top().first, u = pq.top().second;
        pq.pop();
        flag[u] = 1;
        for (auto &pair : a[u])
        {
            int &v = pair.first, &w = pair.second;
            if (flag[v])
                continue;
            if (dis_2[v] > dis_2[u] + w)
            {
                dis_2[v] = dis_2[u] + w;
                pq.push({dis_2[v], v});
            }
        }
    }
    int ans = 0;
    F3(i,1,n){
        ans = max(ans,min(dis_1[i],dis_2[i]) + max_2);
    }
    cout << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}