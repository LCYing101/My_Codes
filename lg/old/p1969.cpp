#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int _maxh=10000,maxn=100000;
int n,h[maxn+5],t[_maxh][maxn];
int hm,temp,l,r;
void init()
{
    cin>>n;
    F(i,1,n){
        cin>>h[i];
        hm=max(hm,h[i]);
        F(j,1,h[i])
        t[j][i]=1;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F(i,1,hm){
        
    }
    return 0;
}