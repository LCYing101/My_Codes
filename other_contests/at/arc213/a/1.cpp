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

const int maxn = 3e4 + 5;
int c[maxn], p[maxn][11];
/* 定义全局变量 */
void solve()
{
    int n, l;
    cin >> n >> l;
    F(n)
    {
        cin >> c[i];
        F3(j, 1, l)
            cin >> p[i][j];
    }
    //如果第i个排列逆序数大于i 则不可能达到这个排列
    //选定一组下标j_1,j_2,...,j_k 使得在第j步时可达到该序列
    //ans=c[j_1...k] 
    //n方不行 需要找到排列之间的关系
    //9！=362880 可以枚举
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}