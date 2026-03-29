//////未高精度 60/100
#include <bits/stdc++.h> 
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl
const int maxn = 1005;
int n;
int kl, kr;
long long ans,pre;
struct mini
{
    int l, r;
};
mini m[maxn];
void init()
{
    cin >> n >> kl >> kr;
    pre=kl;
    F(i, 1, n)
    {
        cin >> m[i].l >> m[i].r;
    }
}

bool cmp(mini &a, mini &b)
{
    return a.l * a.r < b.l * b.r;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    sort(m+1,m+n+1,cmp);
    // std::next_permutation;
    F(i,1,n){
        ans=max(ans,pre/m[i].r);
        pre*=m[i].l;
    }

    cout<<ans<<endl;
    return 0;
}