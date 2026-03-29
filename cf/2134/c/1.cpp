#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int tt,n,a[(int)2e5+5];
/* 定义全局变量 */


int main(int argc, char **argv)
{
    cin >> tt;
    while(tt--){
        ll ans=0;
        cin >> n;
        F(n) cin >> a[i];
        for(int i=2;i<=((n/2)*2);i+=2){
            if(a[i-1]>a[i]) {
                ans+=a[i-1]-a[i];
                a[i-1]=a[i];
            }
            if(a[i+1]>a[i]&&i!=n) {
                ans+=a[i+1]-a[i];
                a[i+1]=a[i];
            }
            if(a[i-1]+a[i+1]>a[i]&&i!=n){
                int temp=a[i-1]+a[i+1]-a[i];
                ans+=temp;
                if(a[i+1]>=temp) a[i+1]-=temp;
                else a[i+1]=0;
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}