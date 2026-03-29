#include <stdio.h>
#include <string.h>
#include <math.h>
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;

int main()
{
    int n;
    scanf("%d", &n);
    if(n<=0) return 0;
    for (int i = n; i >= 2; i--)
    {
        printf("%d bottles of beer on the wall,\n", i);
        printf("%d bottles of beer.\n", i);
        printf("Take one down and pass it around,\n");
        if (i >= 3)
            printf("now there's %d more bottles of beer on the wall!\n", i - 1);
        else if (i == 2)
            printf("now there's %d more bottle of beer on the wall!\n", i - 1);
    }
    printf("1 bottle of beer on the wall,\n");
        printf("1 bottle of beer.\n");
        printf("Take one down and pass it around,\n");
        printf("there's no more bottles of beer on the wall!\n");
    return 0;
}