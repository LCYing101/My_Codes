#include <bits/stdc++.h>
using namespace std;
#define F(i, s, t) for (int i = s; i <= t; ++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn = 200000,maxk=50;
int n, k, p;
int cl[maxk+5][maxn+5];
int now[maxk+5];//当前某种颜色的最新一个编号
long long cnt;
struct hotel
{
    int color, cost, next=0;
} h[maxn + 5];
void init()
{
    int temp;
    cin >> n >> k >> p;
    F(i, 1, n)
    {
        cin >> h[i].color >> h[i].cost;
        int color=h[i].color;
        int cost=h[i].cost;
        cl[color][++now[color]]=i;//把相同颜色整合起来方便二分
        if(cost <= p){
            F(j,temp,i)
            h[j].next=i;//记录每个客栈右边第一个（包括自己）OK的咖啡馆编号 方便二分
            temp=i+1;
        }
    }
}
bool check(int color,int a,int b){
    int namea=cl[color][a] ,nameb=cl[color][b];
    if(h[namea].next<=nameb&&h[namea].next!=0)
    return 1;
    return 0;
}
void pre(int color,int a,int b){
    int namea=cl[color][a] ,nameb=cl[color][b];
    if(h[namea].next<=nameb) cnt++;
}
void bs_search(int color,int ll){
    int r=now[color],l=ll;
    pre(color,l,r);
    while(l!=r){
        int mid=(l+r)>>1;//找编号用cl[color][i]
        if(check(color,l,mid)){
        r=mid;
        cnt+=r-mid;
        }
        else l=mid+1;
    }
}
int main()
{
    init();
    F(i,0,k-1)
    for(int j=now[i]-1;j>=0;j--){
        bs_search(i,j);
    }
    cout<<cnt<<endl;
    return 0;
}