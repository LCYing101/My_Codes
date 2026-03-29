#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int n, a[15], b[15];
/* 定义全局变量 */

int main(int argc, char **argv)
{
    int tt,sum;
    cin >> tt;
    while (tt--)
    {
        sum=0;
        cin >> n;
        F(n) cin >> a[i];
        F(n) cin >> b[i];
        F(n){
            if(a[i]>b[i]) sum+=a[i]-b[i];

        }
        cout<<sum+1<<endl;
    }

    return 0;
}