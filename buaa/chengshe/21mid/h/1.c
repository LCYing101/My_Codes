#include<stdio.h>
int n,m,a[30][30],f[30];
int main(){
    scanf("%d %d\n",&n,&m);
    // printf("%d %d\n", n,m);
    char t1,t2;
    // 邻接矩阵
    for(int i=1;i<=m;i++){
        int a1,a2;
        scanf("%c %c\n",&t1,&t2);
        a1=t1-'A'+1,a2=t2-'A'+1;
        // printf("%d %d\n",a1,a2);
        a[a1][a2]=1,a[a2][a1]=1;
    }
    //求朋友数量
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            if(a[i][j]&&i!=j) f[i]++;
        }
    }
    // 
    int flag=0;
    for(int i=1;i<=n;i++){
        int others=0;
        for(int j=1;j<=n;j++) if(i!=j&&a[i][j]) others+=f[j];
        others/=f[i];
        if(others>f[i]) {printf("%c ",'A'+i-1);flag=1;}
    }
    if(!flag) printf("Not Found");
    printf("\n");
    return 0;
}