#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
const int maxt=1e7+5,maxn=1e4+5;
ll f[maxt],m,t,w[maxn],v[maxn];
/* 定义全局变量 */


int main(int argc, char **argv)
{
    cin >> t >> m;
    F(m) cin >> w[i] >> v[i];
    F3(i,1,m)
    F3(j,w[i],t)
    f[j] = max(f[j] , f[j-w[i]] + v[i]);
    cout << f[t] << endl;
    return 0;
}