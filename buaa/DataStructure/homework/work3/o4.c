#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#define abs(a) ((a) > 0 ? (a) : -(a))
#define F(n) for (int i = 1; i <= n; i++)
#define rof(i, s, t) for (int i = s; i >= t; i--)
#define F3(i, s, t) for (int i = s; i <= t; i++)
#define endl putchar('\n')
typedef long long ll;
typedef unsigned int u;
typedef unsigned long long ull;
typedef unsigned char uc;
// 定义全局变量
typedef struct Node
{
    struct Node *pre;
    struct Node *next;
    char val;
} Node;
bool used_char[200];
char mima[200];
// ASCII 32~126
//
Node *new_node(char val)
{
    Node *q = (Node *)malloc(sizeof(Node));
    q->val = val, q->pre = q->next = NULL;
    return q;
}
void solve()
{
    FILE *fin = fopen("in.txt", "r");
    FILE *fout = fopen("in_crpyt.txt", "w");

    // 构造key环
    char tmp[50], key[200];
    fgets(tmp, 50, stdin);
    int tmp_len = strlen(tmp), key_len = 0;
    F3(i, 0, tmp_len - 1)
    {
        if (used_char[(int)tmp[i]] || (tmp[i] < 32 || tmp[i] > 126))
            continue;
        else
            key[key_len++] = tmp[i], used_char[tmp[i]] = 1;
    }
    F3(i, 32, 126)
    {
        if (used_char[i])
            continue;
        key[key_len++] = i;
    }
    key[key_len] = '\0';

    // 构造双向循环链表list、tail 0~key_len-1
    Node *q, *list = NULL, *tail = NULL;
    F3(i, 0, key_len - 1)
    {
        q = new_node(key[i]);
        if (list == NULL)
            list = tail = q;
        else
            tail->next = q, q->pre = tail, tail = q;
    }
    tail->next = list, list->pre = tail;
    
    // ASCII 32~126
    //  记录当前字符crt并删除 然后ttmp移动到下一个字符并移动crt-1次 mima[crt] = ttmp->val
    //  环中只有一个字符时mima[crt] = primary_ch;
    //  不维护list和tail
    char primary_ch = list->val, crt = list->val;
    Node *ttmp = list;
    while (ttmp->next != ttmp && ttmp->pre != ttmp)
    {
        Node *next = ttmp->next;
        ttmp->pre->next = ttmp->next, ttmp->next->pre = ttmp->pre; // 删除ttmp
        int move = 1;
        ttmp = next;
        while (move < (int)crt)
            ttmp = ttmp->next, move++;
        mima[crt] = ttmp->val;
        crt = ttmp->val;
    }
    mima[crt] = primary_ch;

    // 调试
    // F3(i, 32, 126)
    // printf("%c", mima[i]);
    // endl;
    // 调试

    // 从fin输入 fout输出
    char line[10000];
    while (fgets(line, 9999, fin) != NULL)
    {
        int len = strlen(line);
        F3(i, 0, len - 1)
        {
            if (line[i] >= 32 && line[i] <= 126)
                fputc(mima[line[i]], fout);
            else
                fputc(line[i], fout);
        }
    }
    fclose(fin);
    fclose(fout);
}
int main()
{
    solve();
    return 0;
}