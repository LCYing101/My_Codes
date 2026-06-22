#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define MOD 998244353
#define INF 2147483647
#define eps 1e-9
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define mid(l, r) (((l) + (r)) >> 1)
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define endl putchar('\n')
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
ll qread()
{
    ll k = 0, f = 1;
    char c = getchar();
    for (; !isdigit(c); c = getchar())
        if (c == '-')
            f = -1;
    for (; isdigit(c); c = getchar())
        k = k * 10 + c - '0';
    return k * f;
}
void write(ll x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x < 10)
        putchar(x + '0');
    else
        write(x / 10), putchar(x % 10 + '0');
}
// 定义全局变量
typedef struct
{
    int coef; // 系数
    int exp;  // 指数
} Term;
Term A[2005];
Term B[2005];
Term C[1000005];
int read_poly(Term poly[])
{
    int n = 0;
    int c, e;
    while (scanf("%d %d", &c, &e) == 2)
    {
        poly[n].coef = c;
        poly[n].exp = e;
        n++;
        char ch;
        while ((ch = getchar()) == ' ' || ch == '\t' || ch == '\r')
            ;
        if (ch == '\n' || ch == EOF)
            break;
        else
            ungetc(ch, stdin);
        // 把这个字符退回缓冲区
    }
    return n;
}
int compare(const void *a, const void *b)
{
    Term *t1 = (Term *)a;
    Term *t2 = (Term *)b;
    if (t1->exp > t2->exp)
        return -1;
    if (t1->exp < t2->exp)
        return 1;
    return 0;
}
//
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
void solve()
{
    int n1 = read_poly(A), n2 = read_poly(B);
    qsort(A, n1, sizeof(Term), compare);
    qsort(B, n2, sizeof(Term), compare);
    int n3 = 0;
    F3(i, 0, n1 - 1)
    F3(j, 0, n2 - 1)
    {
        C[n3].exp = A[i].exp + B[j].exp,
        C[n3].coef = A[i].coef * B[j].coef;
        n3++;
    }
    qsort(C, n3, sizeof(Term), compare);
    // c^e
    int i = 0;
    while (i < n3)
    {
        int crt_exp = C[i].exp;
        int crt_coef = 0;
        while (i < n3 && C[i].exp == crt_exp)
            crt_coef += C[i].coef, i++;
        if (crt_coef != 0)
            printf("%d %d ", crt_coef, crt_exp);
    }
    endl;
}
int main()
{
    solve();
    return 0;
}