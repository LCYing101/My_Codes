#include <bits/stdc++.h>
using namespace std;
#define F(i,s,t) for(int i=s;i<=t;++i)
#define fenc cout << "==========\n"
#define log(a) cout << #a " = " << a << endl
const int maxn=1000000;
int n,m,t,ans;
pair<int,int> a[maxn+5];
bool cmp(pair<int,int> a,pair<int,int> b){
    return a.second<b.second;
}
void init(){
    cin>>n;
    F(i,1,n){
        cin>>a[i].first>>a[i].second;
    }
}
//贪心策略：区间右端点符合贪心性质，因为排序后选其他边右边会被挤掉更多空间
int main(){
    init();
    sort(a+1,a+n+1,cmp);
    F(i,1,n){
        if(a[i].first>=t){
            ans++;
            t=a[i].second;
        }
    }
    cout<<ans<<endl;
    return 0;
}