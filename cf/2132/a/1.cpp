#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)

///////////////////////
int t, n, m;
/* 定义全局变量 */

int main(int argc, char **argv)
{
    cin >> t;
    while (t--)
    {
        int cnt=0,cnt1=0;
        char temp, d;
        char a[50],b[50];
        cin >> n;
        F(n) cin >> a[24+i]; // 25 1st 24+n nth
        cin >> m;
        F(m) cin >> b[i];// 1~m
        F3(i,1,m){
            cin >> temp;
            if(temp == 'D') {
                cnt++;
                a[24+n+cnt]=b[i];
            }
            else{
                cnt1++;
                a[25-cnt1]=b[i];
            }
        }
        F3(i,25-cnt1,24+n+cnt) cout<<a[i];
        cout << endl;
    }

    return 0;
}