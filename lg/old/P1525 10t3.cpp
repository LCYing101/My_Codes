#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn = 20000, maxm = 200000;
const long long maxc = 1000000000;
int n, m, maxmad = 0;
struct linklist
{
    typedef struct
    {
        int u, v, w, next;
    } edge;
    edge e[maxm + 5]; // 从0到m-1
    int head[maxn + 5], cnt = 0;
    linklist()
    {
        memset(head, -1, sizeof(head));
    }
    void add(int u, int v, int w)
    {
        e[cnt] = {u, v, w, head[u]};
        head[u] = cnt++;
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
void init()
{
    int a, b, c;
    cin >> n >> m;
    F(i, 1, m)
    {
        cin >> a >> b >> c;
        maxmad = max(maxmad, c);
        e.add2(a, b, c);
    }
    cout << e.cnt << endl;
}
bool flag[maxn + 5];
bool color[maxn + 5];
int mad;
bool dfstu(int u, bool pre)
{
    flag[u] = 1;
    color[u] = !pre;
    for (int i = e.head[u]; i != -1; i = e[i].next)
    {
        if (e[i].w <= mad)
            continue;
        int v = e[i].v;
        if (flag[v] == 0)
        {
            if (dfstu(v, !pre) == 0)
                return false;
        }
        else if (color[u] == color[v])
        {
            return false;
        }
    }
    return true;
}
bool check(int mid)
{
    memset(flag, 0, sizeof(flag));
    memset(color, 0, sizeof(color));
    mad = mid;
    for (int i = 1; i <= n; i++)
    {
        if (flag[i] == 0)
        {
            if (dfstu(1, 0) == 0)
                return false;
        }
    }
    return 1;
}

int bs_search(int l, int r)
{

    while (l < r)
    {
        int m = (l + r) >> 1;
        if (check(m))
            r = m;
        else
            l = m + 1;
    }
    return l;
}
int main()
{
    init();
    // cout << dfs(0, maxmad) << endl;
    // int ans = bs_search(0,maxmad);
    // cout << ans << endl;

    mad = 30452;
    cout << check(30452) << "\n";
    // cout << dfstu(30452) << "\n";
    // cout << dfstu(30451) << "\n";

    return 0;
}
