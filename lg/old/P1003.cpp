#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn = 10000;
int n;
int qx, qy, flag = -1;
struct node
{
    int a, b, g, k;
} a[maxn + 5];

void init()
{
    cin >> n;
    F(i, 1, n)
    cin >> a[i].a >> a[i].b >> a[i].g >> a[i].k;
    cin >> qx >> qy;
}

int main()
{
    init();
    F(i,1,n){
        int sx=a[i].a,nx=a[i].a+a[i].g;
        int ny=a[i].b+a[i].k,sy=a[i].b;
        if(qx>=sx&&qx<=nx&&qy>=sy&&qy<=ny){
        flag=i;
        }
    }
    cout<<flag<<endl;
    return 0;
}