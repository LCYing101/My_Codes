#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn=2e5+5;
int n,a[maxn];
/* 定义全局变量 */
void solve()
{
    int m=-1;
    cin >> n;
    F(n) cin >> a[i];
    sort(a+1,a+n+1);
    for(int i=1;i<=n;i+=2){
        m=max(m,a[i+1]-a[i]);
    }
    cout<<m<<endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}