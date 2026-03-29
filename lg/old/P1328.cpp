#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl

int n, na,nb;
int a[500],b[500],ansa,ansb;
void init()
{
    cin>>n>>na>>nb;
    F(i,1,na)
    cin>>a[i];
    F(i,1,nb)
    cin>>b[i];
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F(i,1,200){
        a[i+na]=a[i];
        b[i+nb]=b[i];
    }
    F(i,1,n){
        if(a[i]==b[i]) continue;
        if(a[i]==1&&(b[i]==0||b[i]==3))
        ansa++;
        else if(a[i]==2&&(b[i]==1||b[i]==4))
        ansa++;
        else if(a[i]==3&&(b[i]==2||b[i]==4))
        ansa++;
        else if(a[i]==4&&(b[i]==0||b[i]==1))
        ansa++;
        else if(a[i]==0&&(b[i]==2||b[i]==3))
        ansa++;
        else ansb++;
    }
    cout<<ansa<<" "<<ansb<<endl;
    return 0;
}