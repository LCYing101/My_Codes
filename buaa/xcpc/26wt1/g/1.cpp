#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 2e5 + 5;

/* 定义全局变量 */
void solve()
{
    int n;
    cin >> n;
    if (n % 2 == 0)
    {
        cout << n / 2 << ' ' << n / 2 << endl;
        return;
    }
    int k = (n + 1) >> 1;
    if (k % 10)
    {
        cout << k << ' ' << k - 1 << endl;
        return;
    }
    //k是10的倍数 k-1比较大
    int cnt = 0,tmp=k;
    while(tmp%10==0){
        cnt++;
        tmp/=10;
    }
    if(cnt%2 == 0){
        int temp = (k-1)%(ll)pow(10,cnt/2);
        int a1=k,a2=k-1;
        a1 += temp,a2 -= temp;
        cout << a1 << ' ' <<a2 << endl;
        return;
    }
    else{
        int a1=k,a2=k-1;
        for(int i=0;i<=cnt-1;i+=2){
            a1+=4*pow(10,i);
            a2-=4*pow(10,i);
        }
        for(int i=1;i<=cnt-1;i+=2){
            a1+=5*pow(10,i);
            a2-=5*pow(10,i);
        }
        cout << a1 << ' ' << a2 << endl;
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}