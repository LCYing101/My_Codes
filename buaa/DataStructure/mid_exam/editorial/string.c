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
// FILE *fin = fopen("filein.txt", "r");
// FILE *fout = fopen("fileout.txt", "w");
char s1[100], s2[100], ch;
int pos, len;
// str在pos位置删除len长度的字符串
void strdel(char *str, int pos, int len)
{
    if (str == NULL || pos < 0 || len <= 0)
        return;
    int str_len = strlen(str);
    if (pos >= str_len)
        return;
    if (pos + len > str_len)
        len = str_len - pos;
    memmove(str + pos, str + pos + len, str_len - pos - len + 1);
}
void strins(char *dest, int pos, const char *src)
{
    if (dest == NULL || src == NULL || pos < 0)
        return;
    int dest_len = strlen(dest);
    int src_len = strlen(src);
    if (pos > dest_len)
        pos = dest_len;
    memmove(dest + pos + src_len, dest + pos, dest_len - pos + 1);
    memcpy(dest + pos, src, src_len);
}
char s[100][50];
int cnt = 10;
int cmp(const void *a, const void *b)
{
    return strcmp((char *)a, (char *)b);
}
void solve()
{
    strcpy(s1, s2);
    // 复制字符串 s2 到字符串 s1。
    strcat(s1, s2);
    // 连接字符串 s2 到字符串 s1 的末尾。
    // 注意 当使用strncat时 需要自己补'\0'
    strlen(s1);
    // 返回字符串 s1 的长度。
    strcmp(s1, s2);
    // 如果 s1 和 s2 是相同的，则返回 0；如果 s1<s2 则返回小于 0；如果 s1>s2 则返回大于 0。
    strchr(s1, ch);
    // 返回一个指针，指向字符串 s1 中字符 ch 的第一次出现的位置,失败返回NULL。
    strstr(s1, s2);
    // 返回一个指针，指向字符串 s1 中字符串 s2 的第一次出现的位置，失败返回NULL。
    // 得到下标：int index = strstr(s1,s2) - s1; 注意指针相减单位是一个类型大小
    strdel(s1, pos, len);
    // s1的pos位置删除len长度字符串
    strins(s1, pos, s2);
    // 在s1的pos位置插入s2,注意初始化时字符串要足够大
    qsort(s, cnt, 50 * sizeof(char), cmp);
    // 按字典序升序排序 注意第三个参数传递的字符串大小
}
int main()
{
    solve();
    return 0;
}