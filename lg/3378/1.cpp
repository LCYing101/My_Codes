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
const int maxn = 1e6 + 5;
int h[maxn], cnt;
/* 定义全局变量 */
void swap(int *a, int *b) //
{
    int temp = *a;
    *a = *b;
    *b = temp;
}
void up(int k)
{
    while (k > 1)
    {
        int fa = k / 2;
        if (h[k] < h[fa]) //
        {
            swap(&h[k], &h[fa]);
            k = fa;
        }
        else
            break;
    }
}
void down(int k)
{
    while (k * 2 <= cnt)
    {
        int t = k * 2;
        if (t + 1 <= cnt && h[t + 1] < h[t])
            t++; // 左子变成右子
        if (h[t] >= h[k])
            break; // 无需下滤了
        swap(&h[k], &h[t]);
        k = t;
    }
}
void push(int data) // 进函数构造的
{
    h[++cnt] = data; //
    up(cnt);
}
int pop() // pop + get_top (( 单独get_top直接h[1]
{
    int _min = h[1];
    h[1] = h[cnt--];
    down(1);
    return _min;
}
void solve()
{
    int n;
    cin >> n;
    int op, tmp;
    while (n--)
    {
        cin >> op;
        if (op == 1)
        {
            cin >> tmp;
            push(tmp);
        }
        else if (op == 2)
        {
            cout << h[1] << endl;
        }
        else
        {
            pop();
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}