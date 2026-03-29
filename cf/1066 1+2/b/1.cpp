#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
/* 定义全局变量 */
void solve()
{
    ll n,x,y;
    cin >> n >> x >> y;
    x = x>0 ? x : -x;
    y = y>0 ? y : -y;
    string s;
    cin >> s;
    ll cnt = 0;
    F3(i,0,n-1) if(s[i] == '8') cnt++;
    // (0,n) ~ (n,0)
    //quan 4 (0,n) (1,n-1) ... (n,0)
    //1 8 (0,n) (1,n) (2,n-1) ... (n,1) (n,0)
    // (cnt,n) (cnt+1,n-1) ... (n,cnt)
    bool flag = 0;
    F3(i,cnt,n){
        if(x<=i && y<=(cnt+n-i)) {
            flag=1;
            break;
        }
    }
    if(flag) cout <<"YES" << endl;
    else cout << "NO" << endl;
    // 4 相当于x，y中最大的减了1 
    // 
    //4 x+y   8 max(x,y) 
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