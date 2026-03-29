#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int, int> P;
#define mid(l, r) ((l + r) >> 1)
#define abs(a) (a > 0 ? a : -a)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define int long long
///////////////////////
const int maxn = 2e5 + 5;
/* 定义全局变量 */
bool a[maxn], b[maxn];
//交换就是改变两个数列1数量的奇偶性，当同奇偶时，交换无用，Tie
//Formally,sum_all=sum_a^sum_b. if sum_all == 0,Tie certainly
//else look at the last pos that someone can change usefully

//做题的反思：一上来，应该关注的问题 一个是最后一个能交换的有最大主动权，至少不输
//另一个问题 就是为什么Tie 显然是因为交换无用 为什么交换无用 发现奇偶性或者数学表示

void solve()
{
    ll n;
    cin >> n;
    bool sum=0;
    F(n) cin >> a[i],sum^=a[i];
    F(n) cin >> b[i],sum^=b[i];
    bool last_A = 0;
    ll l_pos = -1;
    F(n)
    {
        if (a[i] != b[i])
            if (i % 2)
                last_A = 1, l_pos = i;
            else
                last_A = 0, l_pos = i;
    }
    if (l_pos == -1 || !sum)
    {
        cout << "Tie" << endl;
        return;
    }
    else if(last_A){
        cout << "Ajisai" << endl;
        return ;
    }
    else{
        cout << "Mai" << endl;
        return ;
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