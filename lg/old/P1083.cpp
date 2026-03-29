#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define log(a) 
const int maxn = 1000000;
int n, m, r[maxn + 5], c[maxn + 5], c0[maxn + 5];
struct Order
{
    int d, s, t;
} order[maxn + 5];
void init()
{
    cin >> n >> m;
    F(i, 1, n)
    {
        cin >> r[i];
        c0[i] = r[i] - r[i - 1];
    }
    F(i, 1, m)
    cin >> order[i].d >> order[i].s >> order[i].t;
}
bool check(int num)
{
    // F(i,1,m){
    //     c[i]=c0[i];
    // }
    memcpy(c, c0, sizeof(c));
    F(i, 1, num)  
    {
        int &d = order[i].d;
        int &s = order[i].s;
        int &t = order[i].t;
        c[s] -= d;//////////////////差分注意+-
        c[t + 1] += d;/////////////////
    }

    long long sum = 0;
    F(i, 1, n)
    {
        sum += c[i];
        // log(sum);
        if (sum < 0)
            return 0;
    }
    return 1;
}
int bs_search(int l, int r)
{
    while (l != r)
    {
        int mid = (l + r) >> 1;
        log(mid);
        if (check(mid))
            l=mid+1;
        else
            r=mid;
        log(l);
        log(r);
    }
    return l;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    int ans = bs_search(1, m+1);
    log(ans);
    if (ans == m+1)
        cout << "0" << endl;
    else
        cout << "-1" << endl << ans << endl;
    return 0;
}