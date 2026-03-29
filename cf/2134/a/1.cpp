#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int tt,n,a,b;
/* 定义全局变量 */


int main(int argc, char **argv)
{
    cin >> tt;
    while(tt--){
        cin >> n >> a >> b;
        if(n%2 == 1){
            if((a%2 == 1 && b%2 == 1)||(b%2 == 1 && b > a )) 
            {cout<<"YES"<<endl;continue;}
            else {cout<<"NO"<<endl;continue;}
        }
        else{
            if((a%2 == 0 && b%2 == 0)||(b%2 == 0 && b > a )) 
            {cout<<"YES"<<endl;continue;}
            else {cout<<"NO"<<endl;continue;}
        }
    }
    return 0;
}