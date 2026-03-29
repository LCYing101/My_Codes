#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
const int maxn = 12 + 5, maxm = 1e3 + 5;
int n, m, a[maxn][maxn], w;
void init()
{
    memset(a, -1, sizeof(a));
    cin >> n >> m;
    int u, v, ww;
    F(m)
    {
        cin >> u >> v >> ww;
        w=ww;
        if (a[u][v] == -1 || (a[u][v] != -1 && ww < a[u][v]))
            a[u][v] = a[v][u] = ww;
    }
}
bool vis[maxn];
int dis[maxn][maxn]; // dis代表k
void bfs(int s)
{
    memset(vis, 0, sizeof(vis));
    queue<int> q;
    vis[s] = 1;
    dis[s][s] = 0;
    q.push(s);
    while (!q.empty())
    {
        int top = q.front();
        vis[top] = 1;
        q.pop();
        for (int i = 1; i <= n; i++)
        {
            if (a[top][i] == -1 || vis[i]) // 之间没有边
                continue;
            dis[s][i] = min(dis[s][top] + 1, dis[s][i]);
            q.push(i);
        }
    }
}
int ans(int s)
{
    int _ans = 0;
    F(n)
    {
        if (i == s)
            continue;
        _ans += dis[s][i] * w;
    }
    return _ans;
}
int main()
{
    // freopen("name.in", "r", stdin);
    // freopen("name.out", "w", stdout);
    init(); // freopen一定要在输入之前!!
    memset(dis, 0x7f, sizeof(dis));
    int ret = 0x7f7f7f7f;
    // cout<<"w:"<<w<<" ";
    F(n)
    {
        bfs(i);
        ret = min(ans(i), ret);
        // cout << "ans:" << ans(i) << " ";
    }
    // cout << endl;
    // F3(i, 1, n)
    // {
    //     F3(j, 1, n)
    //     {
    //         // cout << "dis:" << dis[i][j] << " ";
    //     }
    //     // cout << endl;
    // }
    cout << ret << endl;
    return 0;
}