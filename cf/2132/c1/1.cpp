#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int t, n,m,san[50];
ll ans;
/* 定义全局变量 */
ll _pow(int x,int y){
    ll temp=1;
    F(y) temp*=x;
    return temp;
}
int main(int argc, char **argv)
{
    cin >> t;
    while (t--)
    {
        ans=0;
        int num=0;
        cin >> n;
        m=n;
        while(m!=0){
            num++;
            san[num]=m%3;
            m/=3;
        }
        F3(i,1,num)
            ans+=(_pow(3,i)+(i-1)*_pow(3,i-2))*san[i];
            cout<<ans<<endl;
    }
    return 0;
}