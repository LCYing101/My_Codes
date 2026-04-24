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
/* 定义全局变量 */
void swap(int *a, int *b) //
{
    int temp = *a;
    *a = *b;
    *b = temp;
}
//private: 
int h[maxn], h_cnt;
void heap_up(int k)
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
void heap_down(int k)
{
    while (k * 2 <= h_cnt)
    {
        int t = k * 2;
        if (t + 1 <= h_cnt && h[t + 1] < h[t])
            t++; // 左子变成右子
        if (h[t] >= h[k])
            break; // 无需下滤了
        swap(&h[k], &h[t]);
        k = t;
    }
}
// public: 
void heap_push(int data) // 进函数构造的
{
    h[++h_cnt] = data;
    heap_up(h_cnt);
}
int heap_top(){return h[1];}
void heap_pop() // pop
{
    h[1] = h[h_cnt--];
    heap_down(1);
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
            heap_push(tmp);
        }
        else if (op == 2)
        {
            cout << h[1] << endl;
        }
        else
        {
            heap_pop();
        }
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    solve();
    return 0;
}