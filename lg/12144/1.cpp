#include <bits/stdc++.h>
using namespace std;
using P = pair<double,double>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
bool cmp(const P a,const P b){
    if(a.first != b.first)
    return a.first < b.first;
    return a.second < b.second;
}
void solve()
{
    int n;
    cin >> n;
    vector<pair<double,double>> a;
    int x,y,r;
    F(n){
        cin >> x >> y >> r;
        double sita = atan2(y,x),fi = asin((double)r/sqrt(x*x+y*y));
        a.emplace_back(make_pair(sita-fi,sita+fi));
    }  
    sort(a.begin(),a.end(),cmp);
    double ret = 0,line = 0;
    for(auto &[L,R]:a){
        // double L = inv.first,R = inv.second;
        line = max(line,L);
        ret += max(0.0,R-line);
        line = max(line,R);
    }
    const double half_pi = acos(-1)/2.00;
    cout <<fixed << setprecision(3) << (half_pi-ret)/half_pi << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

        solve();
    return 0;
}