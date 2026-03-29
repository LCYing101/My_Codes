#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////

/* 定义全局变量 */

int main(int argc, char **argv)
{
    int tt,n;
    cin >> tt;
    while(tt--){
        cin >> n;
        if(n%2 == 0){
            F(n/2-1) cout<<"-1 3 ";
            cout<<"-1 2"<<endl;
        }
        else{
            F(n/2) cout<<"-1 3 ";
            cout<<"-1"<<endl;
        }
    }
    return 0;
}