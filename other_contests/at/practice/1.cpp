#include<bits/stdc++.h>
using namespace std;
int s[100],t[100],nex[100];
char a[10],b[10];
void gbpx(int l,int r)//归并排序
{
	if(l==r)
		return;
	int mid=(l+r)>>1;
	gbpx(l,mid);
	gbpx(mid+1,r);
	int i=l,j=mid+1,k=l;
	while(i<=mid && j<=r)
	{
		char c;
		printf("? %c %c\n",s[i]+64,s[j]+64);
		fflush(stdout);
		scanf(" %c",&c);
		if(c=='>')
			t[k++]=s[j++];
		else
			t[k++]=s[i++];
	}
	for(;i<=mid;i++,k++)
		t[k]=s[i];
	for(;j<=r;j++,k++)
		t[k]=s[j];
	for(i=l;i<=r;i++)
		s[i]=t[i];
}
inline void insert(char x,int L,int R)//二分插入
{
	int l=L,r=R;
	char c;
	while(l<=r)
	{
		int mid=(l+r)>>1;
		printf("? %c %c\n",x,b[mid]);
		fflush(stdout);
		scanf("%c",&c);
		while(c=='\n' || c==' ')
			c=getchar();
		if(c=='>')
			l=mid+1;
		else
			r=mid-1;
	}
	for(register int i=R;i>=l;i--)
		b[i+1]=b[i];
	b[l]=x;
}
int main()
{
	int n,q;
	scanf("%d%d",&n,&q);
	for(register int i=1;i<=n;i++)
		s[i]=i;
	if(n==5)
	{
		char c;
		a[1]='A';
		a[2]='B';
		a[3]='C';
		a[4]='D';
		a[5]='E';
		printf("? %c %c\n",a[1],a[2]);
		fflush(stdout);
		scanf("%c",&c);
		while(c=='\n' || c==' ')
			c=getchar();
		if(c=='>')
			swap(a[1],a[2]);
		printf("? %c %c\n",a[3],a[4]);
		fflush(stdout);
		scanf("%c",&c);
		while(c=='\n' || c==' ')
			c=getchar();
		if(c=='>')
			swap(a[3],a[4]);//Step 1
		printf("? %c %c\n",a[1],a[3]);
		fflush(stdout);
		scanf("%c",&c);
		while(c=='\n' || c==' ')
			c=getchar();
		if(c=='>')
		{
			swap(a[1],a[3]);
			swap(a[2],a[4]);
		}//Step 2
		b[1]=a[1];
		b[2]=a[3];
		b[3]=a[4];
		insert(a[5],1,3);//Step 3
		if(b[1]!=a[5])
			insert(a[2],2,4);
		else
			insert(a[2],3,4);//Step 4
		putchar('!');
		putchar(' ');
		for(register int i=1;i<=5;i++)
			putchar(b[i]);
		fflush(stdout);
		return 0; 
	} 
	gbpx(1,n);
	putchar('!');
	putchar(' ');
	for(register int i=1;i<=n;i++)
		putchar(s[i]+64);
	fflush(stdout);
	return 0;
}