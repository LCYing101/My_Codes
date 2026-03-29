#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;

int main()
{
    int k, form = 0; // void 0 int 1 float 2 lf 3
    char a[100],t;
    scanf("%d\n", &k);
    printf("fn ");
    scanf("%s ", &a);
    // printf("s=%s\n",a);
    if (a[0] == 'i')
        form = 1;
    else if (a[0] == 'f')
        form = 2;
    else if (a[0] == 'd')
        form = 3;
    while((t=getchar())!='(') putchar(t);
    printf("(");
    F(k)
    {
        char temp;
        scanf("%s",&a);
        getchar();
        while((temp=getchar())!=','&&temp!=')') putchar(temp);
        printf(":");
        if(a[0] == 'i') printf("i32");
        else if(a[0] == 'f') printf("f32");
        else printf("f64");
        //
        if (i == k)
            break;
        printf(",");
    }
    printf(")");
    // printf("form=%d\n",form);
    if(form == 1) printf("->i32");
    else if(form == 2) printf("->f32");
    else if(form == 3) printf("->f64");
    printf("\n");
    return 0;
}