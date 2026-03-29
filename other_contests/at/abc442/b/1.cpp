#include <bits/stdc++.h>
using namespace std;
using P = pair<int,int>;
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
void solve()
{

}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int crt = 0;
    bool flag = 0;
    int q,a;
    cin >> q;
    F(q){
        cin >> a;
        if(a == 1){
            crt++;
        }
        else if(a == 2){
            if(crt > 0) crt--;
        }
        else{
            flag = !flag;
        }

        if(flag && crt >=3)
        cout << "Yes" << endl;
        else cout << "No" << endl;
    }
    return 0;
}