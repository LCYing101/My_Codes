#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
const int fx[] = {0, -2, -2, -1, -1, 1, 1, 2, 2},
          fy[] = {0, 1, -1, 2, -2, 2, -2, 1, -1};
P b, h;
bool tu[30][30];
ll f[30][30];
/* 定义全局变量 */
void init()
{
    cin >> b.first >> b.second;
    cin >> h.first >> h.second;
    tu[h.first][h.second] = 1;
    for (int i = 1; i <= 8; i++)
        if (h.first + fx[i] >= 0 && h.second + fy[i] >= 0)
            tu[h.first + fx[i]][h.second + fy[i]] = 1;
}

int main(int argc, char **argv)
{
    memset(tu, 0, sizeof(tu));
    memset(f, 0, sizeof(f));
    init();
    f[0][0] = 1;
    for (int i = 0; i <= b.first; i++)
        for (int j = 0; j <= b.second; j++)
        {
            if (i - 1 >= 0 && !tu[i - 1][j])
                f[i][j] += f[i - 1][j];
            if (j - 1 >= 0 && !tu[i][j - 1])
                f[i][j] += f[i][j - 1];
        }
    cout << f[b.first][b.second] << endl;
    return 0;
}