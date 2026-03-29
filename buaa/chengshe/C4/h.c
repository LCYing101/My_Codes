#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#define MOD 998244353
#define eps 1e-9
#define F(n) for (int i = 1; i <= n; i++)
#define F3(i, s, t) for (int i = s; i <= t; i++)
typedef long long ll;
ll SOLVE(ll n) {
    // char map[] = {0, 1, 2, 3, 4, 6, 7, 8, 9}; 
    // ll result = 0;
    // ll base = 1; 
    // while (n > 0) {
    //     int remainder = n % 10;
    //     int digit = map[remainder];
    //     result += digit * base;
    //     base *= 10; 
    //     n = n/ 10;
    // }

    // return result;
    char digits[] = "012346789";
    ll result = 0;
    ll base = 1;

    while (n > 0) {
        int remainder = n % 9; // 直接取余
        ll digit = digits[remainder] - '0';
        result += digit * base;
        base *= 10;
        n /= 9; // 注意整数除法
    }
    return result;
}
int main()
{
    ll n;
    while (scanf("%lld", &n) != EOF)
    {
        printf("%lld\n",SOLVE(n));
    }
    return 0;
}