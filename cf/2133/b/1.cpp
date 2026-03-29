#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int tt, n, g[(int)2e5 + 5];
ll ans;
/* 定义全局变量 */
bool _cmp(int a,int b){
    return a>b;
}
int main(int argc, char **argv)
{
    cin >> tt;
    while (tt--)
    {
        ans=0;
        cin >> n;
        F(n) cin >> g[i];
        sort(g+1,g+n+1,_cmp);
        if(n%2 == 0) n--;
        for(int i=1;i<=n;i+=2)
        ans+=g[i];
        cout<<ans<<endl;
        // F(n) cout<<g[i]<<" ";
        // cout<<endl;
    }
    return 0;
}