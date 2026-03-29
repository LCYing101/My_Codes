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
    int a,b;
    cin >> a >> b;
    int flag = 0,ta=a,tb=b,crt = 1,cnt=0,ans=0;
    //0 a  1 b
    while((flag && tb >= crt) || (!flag && ta >= crt)){
        if(flag) tb-=crt;
        else ta-=crt;
        crt <<=1;
        cnt++;
        flag = !flag;
    }
    ans = cnt;
    cnt=0,ta=a,tb=b,flag=1,crt=1;
    while((flag && tb >= crt) || (!flag && ta >=crt)){
        if(flag) tb-=crt;
        else ta-=crt;
        crt <<=1;
        cnt++;
        flag = !flag;
    }
    ans = max(ans,cnt);
    cout << ans << '\n';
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