#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define INF 2147483647
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn=2e5+5;
char a[15];
bool flag[15];
/* 定义全局变量 */
void solve()
{
    int n,cnt=0;
    cin >> n;
    F(n){
       cin >> a[i]; 
       if(a[i] == '0') cnt++;
    }
    cout<<cnt<<endl;
    F(n) if(a[i] == '0') cout<<i<<" ";
    cout<<endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}