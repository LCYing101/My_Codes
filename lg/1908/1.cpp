#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using P = pair<ll, ll>;
#define int long long
#define VI vector<ll>
#define VVI vector<vector<ll>>
#define VVP vector<vector<P>>
#define endl '\n'
#define mkp(u, v) make_pair(u, v)
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 5e5 + 5;
int n, a[maxn], c[maxn], cnt;
/* 定义全局变量 */
void msort(int l, int r) // 归并排序
{
    if (l == r)
        return; // bound
    int mid = (l + r) / 2, i = l, j = mid + 1, k = l;
    // 分治
    msort(l, mid), msort(mid + 1, r);
    // 双指针
    while (i <= mid && j <= r)
        if (a[i] <= a[j])
            c[k++] = a[i++];
        else
            c[k++] = a[j++], cnt += mid - i + 1; // ans+=mid-i+1//统计答案
    while (i <= mid)
        c[k++] = a[i++];
    while (j <= r)
        c[k++] = a[j++];
    // 更新原数组
    for (int i = l; i <= r; i++)
        a[i] = c[i];
}
void solve()
{
    cin >> n;
    F(n) cin >> a[i];
    msort(1, n);
    cout << cnt << endl;
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}