#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) cout << #a " = " << a << endl

int a,b,i,c;

void init()
{
    cin>>a>>b;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    for(i;i<=100;i++){
    if(a*i%b==1)
    return 0;
    }
    cout<<i<<endl;

    if(3*7%10==1) cout<<"yes"<<endl;
    else cout<<"flase"<<endl;
    return 0;
}