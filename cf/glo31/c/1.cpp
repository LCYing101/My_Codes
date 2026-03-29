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
const int maxn = 1e5 + 5;
int a[maxn];
/* 定义全局变量 */
// int bit_width(ll n){
//     int bit = 1;
//     while()
// }
void solve()
{
    int n, k;
    cin >> n >> k;
    if (k % 2) // k为奇数
    {
        F(k)
        cout << n << ' ';
        cout << endl;
        return;
    }
    F(k)
    a[i] = 0;
    // k为偶数
    // 对应位置是0 偶数个1 对每一个数而言 高位的1大于所有低位之和 贪心
    // 但是前缀全相同的不能选1 保持不变 前缀不同的全选1

    // 对应位置是1 奇数个1
    // 1的情况 放弃一个 优先从前缀全相同的数中选一个放弃
    // 因为本身该位贡献一定的情况下 让前缀一样的数解放出来 有利于接下来
    // O(klogn)
    int width = 63 - __builtin_clzll(n), pos = 0;
    // cout << "31-b(n)=" << width << endl;
    for (int i = width; i >= 0; i--)
    {
        if ((1LL << i) & n) // 1 奇数个1
        {
            // 1~pos loose   pos+1 ~ n tight
            if(pos<k)
            pos++;
            F3(j, 1, k)
            if (j != pos)
                a[j] |= 1LL << i;
        }
        else // 0
        {
            // 1 ~ pos 是loose 注意偶数个
            F3(j, 1, pos / 2 * 2)
            a[j] |= 1LL << i;
        }
    }
    F(k) cout << a[i] << ' ';
    cout << endl;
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