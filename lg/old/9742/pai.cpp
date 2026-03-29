#include<bits/stdc++.h>
#define gsum(l,r) (sum[r]-sum[l-1])
using namespace std;
typedef long long ll;
const int N=2e5+5;
ll T,n,c[N],tmp,lft,rgt,sum[N],ans1,ans2;
int main(){
	cin>>T;
	while(T--){
		ans1=ans2=0;
		cin>>n;
		for(int i=1;i<=n;i++) scanf("%lld",&tmp);
		for(int i=1;i<=n;i++){
			scanf("%lld",c+i);
			sum[i]=sum[i-1]+abs(c[i]);
		}
		for(lft=1;c[lft]>0&&lft<=n;lft++);
		for(rgt=n;c[rgt]<0&&rgt>=1;rgt--);
		for(int i=1;i<lft;i++) ans1=max(ans1,-c[i]+gsum(i+1,lft-1));
		for(int i=n;i>rgt;i--) ans2=max(ans2,c[i]+gsum(rgt+1,i-1));
		cout<<ans1+ans2+gsum(lft,rgt)<<'\n';
	}
	return 0;
}