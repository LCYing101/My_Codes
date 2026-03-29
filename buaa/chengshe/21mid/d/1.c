#include<stdio.h>
#include<math.h>
int n;
double x[105],y[105],t;
int main(){
    scanf("%d\n",&n);
    for(int i=1;i<=n;i++) scanf("(%lf,%lf)\n",&x[i],&y[i]);
    scanf("theta=%lf",&t);
    for(int i=1;i<=n;i++){
        // printf("%lf %lf\n",x[i],y[i]);
        printf("(%.2lf,%.2lf)\n",x[i]*cos(t)+y[i]*sin(t),y[i]*cos(t)-x[i]*sin(t));
    }
    return 0;
}