#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
int n, a[10], cnt_0, cnt_f1;
/* 定义全局变量 */
void solve()
{
    cnt_0=0,cnt_f1=0;
    cin >> n;
    F(n)
    {
        cin >> a[i];
        if (a[i] == 0)
            cnt_0++;
            else if(a[i] == -1)
            cnt_f1++;
    }
    if(cnt_f1%2 == 0){cout<<cnt_0<<endl;}
    else cout<<cnt_0+2<<endl;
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