#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define mkp(u, v) make_pair(u, v) z
#define endl '\n'
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 1e5 + 5;
int n;
P per[maxn];
/* 定义全局变量 */

void solve()
{
    cin >> n;
    F(n)
    {
        cin >> per[i].first;
    } // x轴坐标
    F(n) cin >> per[i].second; // y轴坐标
    int _max = -INF, _min = INF;
    F(n)
    {
        _max = max(_max, per[i].first + per[i].second);
        _min = min(_min, per[i].first - per[i].second);
    }
    cout << fixed << setprecision(6) << (double)(_max + _min) / 2.0 << endl;
    // sort(per + 1, per + n + 1);
    // int cnt = 1;
    // F3(i, 2, n)
    // {
    //     if (per[i].first == per[cnt].first)
    //     {
    //         per[cnt].second = max(per[i].second, per[cnt].second);
    //     }
    //     else
    //         per[++cnt] = per[i];
    // }
    // n = cnt;

    // double pos = per[n].first;
    // vector<double> l_dis(n + 1), r_dis(n + 1);
    // l_dis[1] = per[1].second;
    // F3(i, 2, n)
    // {
    //     l_dis[i] = max(l_dis[i - 1] + per[i].first - per[i - 1].first, per[i].second);
    // }
    // r_dis[n] = per[n].second;
    // rof(i, n - 1, 1)
    // {
    //     r_dis[i] = max(r_dis[i + 1] + per[i + 1].first - per[i].first, per[i].second);
    // }

    // if (fabs(l_dis[1] - r_dis[1]) < eps)
    // {
    //     cout << per[1].first << endl;
    //     return;
    // }

    // double _min = max(l_dis[1],r_dis[1]);
    // // bool flag = r_dis[1] - l_dis[1] > eps;
    // // F3(i, 2, n)
    // // {
    // //     if ((r_dis[i] - l_dis[i] > eps) != flag)
    // //     {
    // //         double k = (r_dis[i] - l_dis[i - 1] + per[i].first - per[i - 1].first) / 2;
    // //         double tmp = l_dis[i - 1] + k;
    // //         if (tmp < _min)
    // //             pos = per[i - 1].first + k, _min = tmp;
    // //     }
    // //     // i-1的l i的r l_dis[i-1] r_dis[i]
    // // }
    // cout << pos << endl;
    // // printf("%.5lld\n",pos);
}

signed main(int argc, char **argv)
{
    // ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}