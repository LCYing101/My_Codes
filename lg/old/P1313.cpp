#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int _mod=10007;
long long a, b, k, n, m, ans ,x[1010][1010];
long long ansa=1,ansb=1;
void init()
{
    cin >> a >> b >> k >> n >> m;
    a%=_mod;
    b%=_mod;
}
long long mi(long long base,long long n){
    long long ret=1;
    for(;n;n=n>>1){
        if(n&1)
        ret=ret*base%_mod;
        base=base*base%_mod;
    }
    return ret%_mod;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    x[1][1] = x[1][2] = 1;
    F(i, 2, 1000)
    {
        F(j, 1, i + 1){
        x[i][j]=x[i-1][j]+x[i-1][j-1];
        x[i][j]%=_mod;
        }
    }
    ansa=mi(a,n);
    ansb=mi(b,m);
    // log(ansa);log(ansb);log(x[k][n]);log(x[k][m]);
    cout<<(x[k][m+1]*ansa*ansb)%_mod<<endl;
    return 0;
}