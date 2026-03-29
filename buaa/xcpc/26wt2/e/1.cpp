#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
///////////////////////

const int maxn = 1e5 + 5;
bool flag[maxn];
int a[maxn];
/* 定义全局变量 */
void solve()
{
    int n, k;
    cin >> n >> k;
    F3(i, 0, n)
    flag[i] = 0;

    int A,B=0; //A mex B max
    F(n)
    {
        cin >> a[i],B=max(B,a[i]);
        if (a[i] >= 0 && a[i] < n)
            flag[a[i]] = 1;
    }
    if(k == 0){
        cout << n << endl;
        return;
    }
    F3(i,0,n){
        if(!flag[i]){
            A = i;
            break;
        }
    }
    // cout << "mex=" << A << " max="<<B<<endl;
    if(A == B + 1){
        cout << n + k << endl;
        return ;
    }
    else{
        bool ex = 0;
        F(n){
            if(a[i] == (A+B+1)/2){
            ex = 1;
            break;
            }
        }
        if(ex) cout << n << endl;
        else cout << n+1 << endl;
        // if(flag[(A+B+1)/2])
        // cout << n << endl;
        // else cout << n << endl;
    }
}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}