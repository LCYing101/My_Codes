#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
void move(int i, int s, int t)
{
    printf("Electromagnet move disk %d from %d to %d\n", i, s, t);
}
void han(int i, int s, int t, int via)
{
    if (i == 1)
    {
        move(i, s, t);
        return;
    }
    han(i - 1, s, via, t);
    move(i, s, t);
    han(i - 1, via, t, s);
}
int main()
{
    int n, s, t, via;
    scanf("%d%d%d%d", &n, &s, &t, &via);
    han(n, s, t, via);
    return 0;
}