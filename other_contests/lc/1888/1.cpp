#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 2e5 + 5;
int n;
char s[maxn];
/* 定义全局变量 */
int _min(int a, int b, int c)
{
    if (a < b && a < c)
        return a;
    if (b < a && b < c)
        return b;
    return c;
}
int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    char temp;
    while (temp != '0' && temp != '1')
        temp = getchar();
    while (temp != '"')
    {
        s[++n] = temp;
        temp = getchar();
    }
    s[0]=s[n];
    int ans = (int)1e5;
    F3(i, 1, n)
    { // i%n ~ (i+n-1) % n
        int cnt1 = 0;
        F3(j, 0, n - 1)
        {
            if ((int)(s[(i + j) % n]-'0') == (j % 2)) cnt1++;
                // cout<<s[(i + j) % n]<<" "<<j % 2<<endl;
        }
        // cout<<"cnt1="<<cnt1<<endl;
        ans = _min(ans, cnt1, n - cnt1);
    }
    cout << ans << endl;
    return 0;
}