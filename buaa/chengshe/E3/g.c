#include <stdio.h>
#include <string.h>
#include <math.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
int n,m,x0,_y0,x,y;
int main()
{
    scanf("%d%d%d%d%d%d",&n,&m,&x0,&_y0,&x,&y);
    for(int i=x-2;i<=x+2;i++){
        for(int j=y-2;j<=y+2;j++){
            int rx=x0-i,ry=_y0-j;
            if(i == x0 &&j == _y0) printf("+");
            else if(i == x0) printf("-");
            else if(j == _y0) printf("|");
            else if(rx==ry) printf("\\");
            else if(rx==-ry) printf("/");
            else if(rx>0&&ry<0&&rx+ry>0) printf("A");
            else if(rx>0&&ry<0&&rx+ry<0) printf("B");
            else if(rx<0&&ry<0&&(-rx)<(-ry)) printf("C");
            else if(rx<0&&ry<0&&(-rx)>(-ry)) printf("D");
            else if(rx<0&&ry>0&&rx+ry<0) printf("E");
            else if(rx<0&&ry>0&&rx+ry>0) printf("F");
            else if(rx>0&&ry>0&&rx<ry) printf("G");
            else if(rx>0&&ry>0&&rx>ry) printf("H");
        }
        printf("\n");
    }
    return 0;
}