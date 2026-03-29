#include <bits/stdc++.h>
using namespace std;
using P = pair<int,int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 5e5 + 5;
int dp[maxn][2][2]; // i 上一个
/* 定义全局变量 */
void solve()
{
    string s;
    cin >> s;
    int n = s.size();
    F3(i,1,n){
        dp[i][0][0] = dp[i][0][1] = dp[i][1][0] = dp[i][1][1] = 0;
    }
    s = "#" + s;
    if(s[1] != '?') dp[1][1][s[1]-'0'] = 1;
    else dp[1][1][0] =dp[1][1][1] = 1; 
    //
    F3(i,2,n){
        if(s[i] != '?'){
            F3(j,0,1)
            dp[i][j][s[i]-'0'] = (dp[i-1][j][s[i]-'0'] + dp[i-1][!j][!(s[i]-'0')])%MOD;
        }
        else {
            F3(k,0,1)
            F3(j,0,1)
            dp[i][j][k] = (dp[i-1][j][k] + dp[i-1][!j][!k])%MOD;
        }
    }
    cout << (dp[n][n%2][0]+dp[n][n%2][1]+MOD)%MOD << '\n';
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}