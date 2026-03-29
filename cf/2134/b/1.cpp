#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
const int maxn=1e5+5;
int tt,n,k,a[maxn];
/* 定义全局变量 */


int main(int argc, char **argv)
{
    cin >> tt;
    while(tt--){
        int flag=1;//全偶数标记
        cin >> n >> k;
        F(n) {cin >> a[i];if(a[i]%2== 1) flag=0;}
        if(flag) {
                F(n) cout<<a[i]<<" ";
                cout<<endl;continue;}

        if(k%2 == 1){
                F(n) if(a[i]%2 == 1)
                cout<<a[i]+k<<" "; else cout<<a[i]<<" ";
                cout<<endl;continue;
            }
        else{
            F(n) cout<<(ll)a[i]+(ll)k*(a[i]%(k+1))<<" ";
            cout<<endl;
        }
    }
    return 0;
}