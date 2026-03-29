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

const int maxn = 1e3 + 5;
int n, a[maxn], dp[maxn][maxn];
/* 定义全局变量 */
int dfs(int x,int l){ // x l l+1
    if(l > n) return a[x];
    if(l == n) return max(a[l],a[x]);
    if(dp[x][l]) return dp[x][l];
    int l1 = dfs(l+1,l+2) + max(a[x],a[l]),//1 2
    l2 = dfs(l,l+2) + max(a[x],a[l+1]),// 1 3
    l3 = dfs(x,l+2) + max(a[l],a[l+1]);// 2 3
    return dp[x][l] = min(l1,min(l2,l3));
}
void output(int x,int l){
    if(l > n){
        cout << x << endl;
        return;
    }
    if(l == n){
        cout << l << ' ' << x << endl;
        return ;
    }
    int l1 = dfs(l+1,l+2) + max(a[x],a[l]),//1 2
    l2 = dfs(l,l+2) + max(a[x],a[l+1]),// 1 3
    l3 = dfs(x,l+2) + max(a[l],a[l+1]);// 2 3
    if(l1 <= l2 && l1 <= l3){
        cout << x << ' ' << l << endl;
        output(l+1,l+2);
    }
    else if(l2 <=l1 && l2 <= l3){
        cout << x << ' ' << l+1 << endl;
        output(l,l+2);
    }
    else{
        cout << l << ' ' << l+1 << endl;
        output(x,l+2);
    }
}
void solve()
{
    cin >> n;
    F(n) cin >> a[i];
    cout << dfs(1,2) << endl;
    output(1,2);
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

    solve();

    return 0;
}