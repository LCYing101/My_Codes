#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
/* 定义全局变量 */
struct tj
{
    ll tid, pid, state;
} tj[1005];
struct team_status
{
    ll last_ac = -1, last_yxac = -1;
    ll ac_cnt = 0, one_time = -1;
    bool ac[105];
} team[1005];
ll n, t, p, k;
void k1(){
    int pos = -1, latetime = -1;
    F(n)
    {
        if (team[i].last_ac > latetime)
            latetime = team[i].last_ac, pos = i;
    }
    cout << pos << ' ';
}
void k2(){
    int pos = -1, latetime = -1;
    F(n)
    {
        if (team[i].last_yxac > latetime)
            latetime = team[i].last_yxac, pos = i;
    }
    cout << pos << ' ';
}
void k3(){
    int pos = -1, latetime = -1;
    F(n)
    {
        if (team[i].last_yxac > latetime && team[i].ac_cnt < k)
            latetime = team[i].last_yxac, pos = i;
    }
    cout << pos << ' ';
}
void k4(){
    int pos = -1, latetime = -1;
    F(n)
    {
        if (team[i].one_time > latetime)
            latetime = team[i].one_time, pos = i;
    }
    cout << pos << ' ';
}
void solve()
{
    cin >> n >> t >> p >> k;
    F(n)
    {
        cin >> tj[i].tid >> tj[i].pid >> tj[i].state;
        if (tj[i].state == 0)
            continue;
        else
        {
            int tid = tj[i].tid, pid = tj[i].pid;
            team[tid].last_ac = i;
            if (!team[tid].ac[pid])
                team[tid].last_yxac = i,
                team[tid].ac[pid] = true,
                team[tid].ac_cnt++;
            if (team[tid].one_time == -1)
                team[tid].one_time = i;
        }
    }
    k1();
    k2();
    k3();
    k4();
    // putchar('\n');
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    cout << endl;
    return 0;
}