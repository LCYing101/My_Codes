#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int h, s[15];
/* 定义全局变量 */
void init()
{
    F(10)
        cin >> s[i];
    cin >> h;
    h += 30;
}

int main(int argc, char **argv)
{
    init();
    int ans = 0;
    F(10)
    if (h >= s[i]) ans++;
    cout << ans << endl;
    return 0;
}