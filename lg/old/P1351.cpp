#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int maxn = 200000, _mod = 10007; // maxm=maxn-1
int n, point[maxn + 5],p_sum[maxn+5],p_max[maxn+5];
struct linklist
{
    struct edge
    {
        int u, v, w, next;
        long long _max, _sum;
    };
    edge e[maxn + 5];
    int h[maxn + 5], cnt;
    linklist()
    {
        memset(h, -1, sizeof(h));
        cnt = 0;
    }
    void add(int u, int v, int w)
    {
        e[cnt++] = {u, v, w, h[u]};
        h[u] = cnt;
    }
    void add2(int u, int v, int w)
    {
        add(u, v, w);
        add(v, u, w);
    }
    edge &operator[](int i)
    {
        return e[i];
    }
} e;
struct dijkstra
{
    int dis[maxn];
    bool vis[maxn];
    typedef pair<int, int> P; // 第一个存储距离，第二个编号
    priority_queue<P, vector<P>, greater<P>> q;
    dijkstra()
    {
        memset(dis, 0x7f, sizeof(dis));
        memset(vis, 0, sizeof(vis));
    }
    void work(int s)
    {
        dis[s] = 0;
        q.push(make_pair(0, s));
        while (!q.empty())
        {
            int uu = q.top().second;
            q.pop();
            if (vis[uu])
                continue;
            vis[uu] = 1; //???

            for (int i = e.h[uu]; ~i; i = e[i].next)
            {
                int &v = e[i].v, &w = e[i].w;
                if (vis[v] == 0 && dis[uu] + w < dis[v])
                {
                    dis[v] = dis[uu] + w;
                    q.push(make_pair(dis[v], v));
                }
            }
        }
    }
} d;
void init()
{
    int u, v, w;
    cin >> n;
    F(i, 1, n - 1)
    {
        cin >> u >> v;
        e.add2(u, v, 1);
    }
    F(i, 0, n - 1)
    cin >> point[i];
}
void find()
{ // 子节点处理
    int _max;
    long long sum;
    F(i, 0, n - 1)
    {
        sum = 0;
        _max = 0;
        for (int j = e.h[i]; ~j; j = e[j].next)
        {
            // e[j].v ->附近的点
            int p = e[j].v;
            sum += point[p];
            sum %= _mod;
            _max = max(_max, point[p]);
        }
        p_sum[i] = sum % _mod;
        p_max[i] = _max;
    }
}
void deal()
{
    long long ans_max=0,ans_tot=0;//最后ans_tot/=2
    F(i,0,n-1){
        long long sl_max=0,sl_tot=0;
        for(int j=e.h[i];~j;j=e[j].next){
            int p=e[j].v;
            sl_tot+=(p_sum[p]-point[i])*point[i];
            sl_tot%=_mod;
            if(sl_max<(p_max[p]*point[i]))
            sl_max=p_max[p];
        }
        ans_tot+=sl_tot;
        ans_tot%=_mod;
        ans_max=max(ans_max,sl_max);
    }
    ans_tot/=2;
    cout<<ans_max<<endl<<ans_tot<<endl;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    find();
    deal();
    return 0;
}