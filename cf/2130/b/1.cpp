#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int n, s, a[55], sum;

/* 定义全局变量 */
void init()
{
    sum = 0;
    cin >> n >> s;
    F(n)
    {
        cin >> a[i];
        sum += a[i];
    }
}

int main(int argc, char **argv)
{
    int t;
    cin >> t;
    for (int i = 1; i <= t; i++)
    {
        init();
        if (sum > s)
        {
            F3(j, 1, n)
            cout << a[j] << " ";
            cout << endl;
            continue;
        }
        else if (sum == s || sum < s - 1)
        {
            cout << -1 << endl;
            continue;
        }
        else
        { // sum == s-1 0..2..1
            int c0 = 0, c2 = 0;
            F3(j, 1, n)
            if (a[j] == 0) c0++;
            else if (a[j] == 2) c2++;
            F3(j,1,c0) cout<<0<<" ";
            F3(j,1,c2) cout<<2<<" ";
            F3(j,1,n-c0-c2) cout<<1<<" ";
            cout << endl;
        }
    }
    return 0;
}