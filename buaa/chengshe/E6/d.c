#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
char m[505],s[505][505];
int a[505],c[505];
void msort(int b,int e)//归并排序
{
    if(b==e)  
		return;
    int mid=(b+e)/2,i=b,j=mid+1,k=b;
    msort(b,mid),msort(mid+1,e);
    while(i<=mid&&j<=e)
    	if(strcmp(s[a[i]],s[a[j]])<=0)
    		c[k++]=a[i++];
    	else
    		c[k++]=a[j++];//统计答案
    while(i<=mid)
    	c[k++]=a[i++];
    while(j<=e)
    	c[k++]=a[j++];
    for(int l=b;l<=e;l++)
    	a[l]=c[l];
} 

int main()
{
    scanf("%s",m);
    int len = strlen(m);
    // printf("%d\n",len);
    F3(i,0,len - 1){
        F3(j,i,len - 1){
            s[i+1][j-i] = m[j];
        }
    }
    // F3(i,1,len) printf("%s\n",s[i]);
    F(len) a[i] = i;
    msort(1,len);
    F(len) printf("%d ",a[i]);
    printf("\n"); 
    return 0;
}