#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn = 200000, maxk = 50;
int n, k, p, cnt, cl[maxk][maxn + 1], now[maxk]; // 当前某种颜色的最新一个编号
struct hotel
{
    int color, next = 0;
} h[maxn + 5];
void init()
{
    int temp = 1, cost;
    cin >> n >> k >> p;
    F(i, 1, n)
    {
        cin >> h[i].color >> cost;
        int color = h[i].color;
        cl[color][++now[color]] = i; // 把相同颜色整合起来
        if (cost <= p)
        {
            F(j, temp, i)
            h[j].next = i; // 记录每个客栈右边第一个（包括自己）OK的咖啡馆编号
            temp = i + 1;
        }
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    init();
    F(i, 1, n)
    {
        int color = h[i].color;
        int last = now[color];
        for (int j = last; cl[color][j] != i; j--)
            if (h[i].next <= cl[color][j] && h[i].next != 0)
                cnt++;
    }
    cout << cnt << endl;
    return 0;
}