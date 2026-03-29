#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll t, x;
int main()
{
    while (scanf("%lld%lld", &t, &x) != EOF)
    {
        ll temp = t;
        ll y, m, d, c;
        y = temp % 100, temp /= 100;
        c = temp % 100, temp /= 100;
        d = temp % 100, temp /= 100;
        m = temp;
        if (m == 1 || m == 2)
        {
            m += 12;
            y--;
            if(y<0) y+=100,c-=1;
        }
        ll w = (c / 4 - 2 * c + y + y / 4 + (13 * (m + 1) / 5) + d - 1 ) % 7;
        w = (w + x + 7) % 7;
        // printf("%lld\n",w);
        switch (w)
        {
        case (1):
            printf("Monday\n");
            break;
        case (2):
            printf("Tuesday\n");
            break;
        case (3):
            printf("Wednesday\n");
            break;
        case (4):
            printf("Thursday\n");
            break;
        case (5):
            printf("Friday\n");
            break;
        case (6):
            printf("Saturday\n");
            break;
        case (0):
            printf("Sunday\n");
            break;
        }
    }
    return 0;
}