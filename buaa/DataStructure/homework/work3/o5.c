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
typedef struct WORD
{
    int fre;
    char *w;
} WORD;
WORD Word[10000];
int word_cnt = 0;
int cmp(const void *a, const void *b)
{
    WORD *wa = (WORD *)a, *wb = (WORD *)b;
    return strcmp(wa->w, wb->w);
}
//
// FILE *fout = fopen("fileout.txt", "w");
void solve()
{
    FILE *fin = fopen("article.txt", "r");
    char line[1000], word[500];
    int word_len = 0;
    while (fgets(line, 999, fin))
    {
        int len = strlen(line);
        F3(i, 0, len - 1)
        {
            int ch = line[i];
            if (ch >= 'A' && ch <= 'Z')
                ch = ch - 'A' + 'a';
            if (ch < 'a' || ch > 'z')
            {
                if (word_len == 0)
                    continue;
                // 结算word
                word[word_len] = '\0';
                bool find = 0;
                F3(j, 0, word_cnt - 1)
                {
                    if (!strcmp(Word[j].w, word))
                    {
                        Word[j].fre++;
                        find = 1;
                        break;
                    }
                }
                if (!find)
                {
                    Word[word_cnt].fre = 1;
                    Word[word_cnt].w = malloc(sizeof(char) * word_len);
                    strcpy(Word[word_cnt++].w, word);
                }
                word_len = 0;
            }
            else
            {
                word[word_len++] = ch;
            }
        }
    }
    qsort(Word, word_cnt, sizeof(WORD), cmp);
    F3(i, 0, word_cnt - 1)
    printf("%s %d\n", Word[i].w, Word[i].fre);
}
int main()
{
    solve();
    return 0;
}
