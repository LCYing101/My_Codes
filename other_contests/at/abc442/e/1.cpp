#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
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
int to[maxn];
struct tp
{
    int first, second, id;
} p[maxn];
bool cmp(tp a, tp b)
{
    return atan2(a.first, a.second) > atan2(b.first, b.second);
}
void solve()
{
    int n, q;
    cin >> n >> q;
    F(n) cin >> p[i].first >> p[i].second, p[i].id = i;
    sort(p + 1, p + n + 1, cmp);
    F(n) to[p[i].id] = i;
    int a, b;
    F(q){
        cin >> a >> b;
        //p[to[a]] p[to[b]]
        if(to[a] < to[b]){
            // int ans = to[b] - to[a] + 1;
            int la = atan2(p[to[a]].first,p[to[a]].second),ra = atan2(p[to[b]].first,p[to[b]].second);
            
            int l = to[a],r = to[b];
            while(l >1 && fabs(la-atan2(p[l-1].first,p[l-1].second)) < eps) l--;
            while(r <n && fabs(ra - atan2(p[r+1].first,p[r+1].second) < eps))r++;
            cout << r-l+1 << endl;
        }
        else{
            //to[a] > to[b]
            int la = atan2(p[to[a]].first,p[to[a]].second),ra = atan2(p[to[b]].first,p[to[b]].second);
            int l = to[a],r = to[b];
            while(l <n && fabs(la-atan2(p[l+1].first,p[l+1].second)) < eps) l++;
            while(r >1 && fabs(ra - atan2(p[r-1].first,p[r-1].second) < eps))r--;
            cout << n-l+1+r << endl;
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}