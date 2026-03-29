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

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void dfs(int x,VI &l,VI &r,VI &a){
    cout << x << ' ';
    if(l[x]) dfs(l[x],l,r,a);
    if(r[x]) dfs(r[x],l,r,a);
}
void solve()
{
    int n;
    cin >> n;
    VI a(n + 1),l(n+1),r(n+1);
    int root,tmp;
    F(n)
    {
        cin >> tmp;
        a[tmp] = i;
    }
    VI stk;
    F3(i, 1, n)
    {
        int last = -1;
        while (!stk.empty() && a[stk.back()] > a[i])
            last = stk.back(), stk.pop_back();
        // 栈顶右孩子 当前左孩子
        if (!stk.empty())
            r[stk.back()] = i;
        else
            root = i;
        if (last != -1)
            l[i] = last;
        stk.push_back(i);
    }
    dfs(root,l,r,a);
    cout << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    
        solve();
    
    return 0;
}