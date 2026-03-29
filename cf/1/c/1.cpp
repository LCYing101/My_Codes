#include <bits/stdc++.h>
using namespace std;
using P = pair<int,int>;
using ll = long long;
using ull = unsigned long long;
#define int long long
#define endl '\n'
#define mid(l, r) ((l + r) >> 1)
#define rof(i,s,t) for(int i=s;i>=t;i--)
#define F(n) for (int i = 1; i <= n; ++i)
#define F3(i, s, n) for (int i = s; i <= n; ++i)
#define MOD 998244353
#define INF 2147483647
#define eps 1e-3
#define EPS 1e-14
///////////////////////
const double Pi = acos(-1);
double x[3],y[3];
/* 定义全局变量 */
double dis(double x1,double y1,double x2,double y2){
    return sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
}
double gcd(double a,double b) {    //double类型的最大公约数
    if(fabs(b)<eps)
        return a;
    if(fabs(a)<eps)
        return b;
    return gcd(b,fmod(a,b));    //fmod(a,b), double类型的取模
}
void solve()
{
    F3(i,0,2)
    cin >> x[i] >> y[i];
    double a = dis(x[1],y[1],x[2],y[2]),
    b = dis(x[1],y[1],x[0],y[0]),
    c = dis(x[0],y[0],x[2],y[2]),
    p = (a+b+c)/2;
    double S = sqrt(p*(p-a)*(p-b)*(p-c)),R = a*b*c/(S*4);
    double _a=acos(1-(a*a)/(2*R*R)+EPS),_b=acos(1-(b*b)/(2*R*R)+EPS),_c=Pi*2-_a-_b;
    // cout << _a <<' '<<_b<<' '<<_c<<' ';
    double t = gcd(_a,gcd(_b,_c));
    cout << fixed << setprecision(6) << (Pi*R*R*sin(t))/t << endl;

}

signed main(int argc, char **argv)
{
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);

        solve();
    
    return 0;
}