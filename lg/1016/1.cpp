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
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
struct Station
{
    double dis, price;
};
vector<Station> sta;
double dis, cap, per_dis, ans = INF;
int n;
void dfs(int cur_pos, double cur_cap, double sum)
{
    // 特判加到终点的情况
    if (dis - sta[cur_pos].dis - cap * per_dis < eps)
    {
        // 还要(dis-sta[cur_pos].dis)/per_dis升的油 已有cur_cap升油
        double need = (dis - sta[cur_pos].dis) / per_dis;
        if (cur_cap - need > -eps)
            ans = min(ans, sum);
        else
            ans = min(ans, sum + (need - cur_cap) * sta[cur_pos].price);
    }
    int r = cur_pos;
    double r_max = sta[cur_pos].dis + cap * per_dis;
    F3(i, cur_pos + 1, n)
    {
        if (r_max - sta[i].dis >= -eps)
            r = i;
        else
            break;
    }
    F3(i, cur_pos + 1, r)
    {
        // 加满cap
        // 花钱为 (cap-cur_cap)*sta[i].price
        double inv_dis = sta[i].dis - sta[cur_pos].dis;
        dfs(i, cap - inv_dis / per_dis, sum + (cap - cur_cap) * sta[cur_pos].price);
        // 加到各个油站 注意考虑没加油的情况
        // 需要的油 inv_dis/per_dis 已有油 cur_cap
        if (cur_cap * per_dis - inv_dis > eps)
            dfs(i, cur_cap - inv_dis / per_dis, sum);
        else
            dfs(i, 0, sum + (inv_dis / per_dis - cur_cap) * sta[cur_pos].price);
    }
}
void solve()
{
    double tmp;
    cin >> dis >> cap >> per_dis >> tmp >> n;
    sta.resize(n + 1);
    sta[0].dis = 0, sta[0].price = tmp;
    double max_dis = 0;
    F(n)
    {
        cin >> sta[i].dis >> sta[i].price;
        max_dis = max(max_dis, sta[i].dis - sta[i - 1].dis);
    }
    max_dis = max(max_dis, dis - sta[n].dis);
    if (max_dis - cap * per_dis > eps)
    {
        cout << "No Solution\n";
        return;
    }
    dfs(0, 0.0, 0.0);
    cout << fixed << setprecision(2) << ans << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}