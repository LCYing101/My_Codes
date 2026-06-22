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
bool cmp(int a, int b)
{
    return a > b;
}
void solve()
{
    int n;
    cin >> n;
    VI a(n);
    for (auto &i : a)
        cin >> i;
    VI b = a;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end(), cmp);
    int s1=0,s2=0;
    for(auto &i : a){
        if(s1>=i)s1++;
        else s1--;
    }
    for(auto &i:b){
        if(s2 >=i) s2++;
        else s2--;
    }
    cout << s1 << ' ' << s2 << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}