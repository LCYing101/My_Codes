#include <iostream>
#include <algorithm>
#define F(i, m, n) for (int i = m; i <= n; i++)
using namespace std;
const int _max = 500;
int m, n, ret;
struct Node
{
    int h, l, r;
    bool flag = 0;
} a[_max + 5][_max + 5];
struct lr
{
    int l, r;
} b[_max + 5];
void input()
{
    cin >> n >> m;
    F(i, 1, n)
    F(j, 1, m)
    cin >> a[i][j].h;
    F(i, 1, m)
    {
        a[n][i].l = i;
        a[n][i].r = i;
    }
}
bool cmp(int x1, int y1, int x2, int y2)
{
    return a[x1][y1].h > a[x2][y2].h ? 1 : 0;
}
void update(int x, int y, int x1, int y1)
{
    a[x][y].l = min(a[x][y].l, a[x1][y1].l);
    a[x][y].r = max(a[x][y].r, a[x1][y1].r);
}
void dfs(int x, int y)
{
    if (a[x][y].flag)
        return;
    a[x][y].flag = 1;
    if (x - 1 > 0 && cmp(x, y, x - 1, y))
    {
        dfs(x - 1, y);
        update(x, y, x - 1, y);
    }
    if (y - 1 > 0 && cmp(x, y, x, y - 1))
    {
        dfs(x, y - 1);
        update(x, y, x, y - 1);
    }
    if (x + 1 <= n && cmp(x, y, x + 1, y))
    {
        dfs(x + 1, y);
        update(x, y, x + 1, y);
    }
    if (y + 1 <= m && cmp(x, y, x, y + 1))
    {
        dfs(x, y + 1);
        update(x, y, x, y + 1);
    }
}
void pre()
{
    F(i, 1, m)
    {
        if (!a[n][i].flag)
            ret++;
        b[i].r = a[1][i].r; // 转成一维
        b[i].l = a[1][i].l; //
    }
}
bool cmp1(lr x, lr y)
{
    if(x.l==y.l)
        return x.r < y.r;
    return x.l < y.l ;
}
int edge, cnt, temp;
int main()
{
    input();
    F(i, 1, m)
    dfs(1, i);
    pre();
    /////case0
    if (ret != 0)
    {
        cout << "0" << endl;
        cout << ret << endl;
        return 0;
    }
    ///////case0
    cout << "1" << endl;

    sort(b + 1, b + m + 1, cmp1);
    edge = -1;
    F(i, 1, m)
    {
        if (b[i].r <= edge)
            continue;
        if (i == m)
            cnt++;
        temp = max(temp, b[i].r);
        if (b[i].l > edge)
        {
            cnt++;
            edge = temp;
            temp = 0;
        }
    }
    cout << cnt << endl;
    return 0;
}