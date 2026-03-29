#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int t;
ll n,m,ans[100];
/* 定义全局变量 */
ll _pow(int x,int y){
    ll temp=1;
    F(y) temp*=x;
    return temp;
}

int main(int argc, char **argv)
{
    cin >> t;
    while(t--){
        cin >>n;
        m=n;
        int cnt=0,num=0;// weishu
        while(m!=0){
            m/=10;
            cnt++;
        }
        for(int i=cnt;i>=1;i--){
            if(n % (_pow(10,i)+1) == 0)
            {
                num++;
                ans[num] = n/(_pow(10,i)+1);
            }
        }

        if(num == 0) cout<<0<<endl;
        else {
            cout<<num<<endl;
            F(num) cout<<ans[i]<<" ";
            cout<<endl;
        }
    }

    return 0;
}