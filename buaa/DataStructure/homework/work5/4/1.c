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

//
// FILE *fout = fopen("fileout.txt", "w");
typedef struct Node
{
    char s[100];
    int freq;
    struct Node *left, *right;
} Node;
Node *insert(Node *rt, Node *tmp)
{
    if (rt == NULL)
        return tmp;
    int cmp = strcmp(tmp->s, rt->s);
    if (!cmp)
    {
        rt->freq++;
        return rt;
    }
    if (cmp < 0)
        rt->left = insert(rt->left, tmp);
    else
        rt->right = insert(rt->right, tmp);
    return rt;
}
void visit(Node *rt)
{
    if (rt->left)
        visit(rt->left);
    printf("%s %d\n", rt->s, rt->freq);
    if (rt->right)
        visit(rt->right);
}
void solve()
{
    FILE *fin = fopen("article.txt", "r");
    char ch;
    char tmp[100];
    int len = 0;
    Node *tt, *root = NULL;
    while (fscanf(fin, "%c", &ch) != EOF)
    {
        if (!isalpha(ch))
        {
            if (!len)
                continue;
            tmp[len] = '\0', len = 0;
            tt = (Node *)malloc(sizeof(Node));
            tt->left = tt->right = NULL, strcpy(tt->s, tmp), tt->freq = 1;
            root = insert(root, tt);
        }
        else
        {
            if (isupper(ch))
                tmp[len++] = tolower(ch);
            else
                tmp[len++] = ch;
        }
    }
    if (len)
    {
        tmp[len] = '\0';
        tt = (Node *)malloc(sizeof(Node));
        tt->left = tt->right = NULL, strcpy(tt->s, tmp);
        root = insert(root, tt);
    }
    printf("%s %s ", root->s, root->right->s);
    if (root->right->right)
        printf("%s\n", root->right->right->s);
    else
        endl;
    visit(root);
}
int main()
{
    solve();
    return 0;
}