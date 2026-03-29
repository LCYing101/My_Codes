#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> P;
//////// 常用宏
#define INF 2147483647
#define F(n) for (int i = 1; i <= n; ++i)
#define FF(i, n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
///////////////////////
const int maxn = 2e5 + 5;
/* 定义全局变量 */
void solve()
{
    int n, k, line;
    cin >> n >> k; // k = n^2 - 1 NO
    if (k == n * n - 1)
    {
        cout << "NO" << endl;
        return;
    }
    else if(k == n * n){
        cout << "YES" << endl;
        F3(i,1,n){
            F3(j,1,n) cout<<"U";
            cout<<endl;
        }
        return ;
    }
    else
        cout << "YES" << endl;
    ////////
    line = k/n;
    //line
    F3(i, 1, line)
    {
        F3(j, 1, n)
        {
            cout << "U";
        }
        cout << endl;
    }
    // 1
    //(line+1)th
    if(line + 1 == n){
        F(k-line*n)cout<<"L";
        F(n-k+line*n-1) cout<<"R";
        cout<<"L"<<endl;
        return ;
    }
    F(k - line * n) cout <<"L";
    F(n-k+line*n) cout<<"D";
    cout<<endl;
    //
    F3(i,1,n - line - 2){
        F3(j,1,n) cout << "D";
        cout<<endl;
    }
    // 1
    F(n-1) cout << "R";
    cout<<"L"<<endl;
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}