#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
const int maxn=3500,maxm=13000;
int n,m,w[maxn],d[maxn],f[maxm];
/* 定义全局变量 */


int main(int argc, char **argv)
{
    cin >> n >> m;
    F(n) cin >> w[i] >> d[i];
    F3(i,1,n)
    //for(int )
    for(int j=m;j>=w[i];j--)
    f[j]=max(f[j],f[j-w[i]]+d[i]);
    cout<< f[m]<<endl;
    return 0;
}