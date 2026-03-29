#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 2e5 + 5;
int n, k, l, r, a[maxn], bat[maxn];
P nn[maxn];
/* 定义全局变量 */
bool cmp(P a, P b)
{
    if (a.first == b.first)
        return a.second < b.second;
    return a.first < b.first;
}
void solve()
{
    memset(bat, 0, sizeof(bat));
    cin >> n >> k >> l >> r;
    F(n)
    {
        cin >> nn[i].first;
        nn[i].second = i;
    }
    if (r < k)
    {
        cout << 0 << endl;
        return;
    }
    if (k > l)
        l = k;
    sort(nn + 1, nn + n + 1, cmp);
    int ha = 1;
    F(n)
    {
        if (nn[i].first == nn[i - 1].first)
            a[nn[i].second] = ha;
        else
            a[nn[i].second] = ++ha;
    }
    ////
    ll ans = 0, dif = 0, lft = 1, rr = 1;
    while (lft <= rr &&lft <= n)
    {
        //向右拓展 此时dif < k
        while(rr-lft+1<l){
        rr++;
        if (bat[a[rr]] == 0)
            dif++;
        bat[a[rr]]++;
        }
        // 
        if (dif == k)
        {
            ans++;
            while (bat[a[lft + 1]] > 1&&lft<rr)
            {
                lft++;
                ans++;
            }
        }
        else if(dif>k){
            
        }
    }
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