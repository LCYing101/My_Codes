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
    string s;
    cin >> s;
    //l r -> s
    //u 1 0  2 1  3 1  4 2 
    int cnt = 0;
    if(s[0] == 'u') s[0]='s',cnt++;
    if(s[s.size()-1] == 'u') s[s.size()-1] = 's',cnt++;
    int crt = 0;
    for(int i=0;i<s.size();i++){
        if(s[i] == 's'){
            cnt += crt/2;
            crt = 0;
        }
        else crt++;
    }
    cout << cnt << endl;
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