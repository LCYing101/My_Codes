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
    int input_id;             // 输入顺序（用于稳定排序）
    int year;                 // 发表年份
    char first_author[200];   // 第一作者（用于按名字排序）
    char formatted_str[1024]; // 最终格式化好的字符串（不含ID部分）
} Reference;

// 比较函数，用于qsort排序
int compare(const void *a, const void *b)
{
    Reference *ref1 = (Reference *)a;
    Reference *ref2 = (Reference *)b;

    // 1. 按年份由近至远（降序）
    if (ref1->year != ref2->year)
    {
        return ref2->year - ref1->year;
    }

    // 2. 年份相同，按第一作者姓名排序（字典序由小到大）
    int name_cmp = strcmp(ref1->first_author, ref2->first_author);
    if (name_cmp != 0)
    {
        return name_cmp;
    }

    // 3. 姓名也相同，按输入顺序先后
    return ref1->input_id - ref2->input_id;
}

int main()
{
    Reference refs[150];
    int count = 0;
    char line[1024];
    while (fgets(line, sizeof(line), stdin))
    {
        int len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r' ||
                           line[len - 1] == ' ' || line[len - 1] == '\t' || line[len - 1] == '\x1a'))
        {
            line[len - 1] = '\0';
            len--;
        }
        if (len == 0)
            continue; // 忽略空行

        // 定位前两个句号
        char *dot1 = strchr(line, '.');
        char *dot2 = strchr(dot1 + 1, '.');

        // 提取原始作者部分
        char raw_authors[1024] = {0};
        strncpy(raw_authors, line, dot1 - line);

        // 提取年份部分
        char raw_year[256] = {0};
        strncpy(raw_year, dot1 + 1, dot2 - (dot1 + 1));
        int year = atoi(raw_year); // atoi 会自动忽略前导空格提取数字

        // 提取剩余部分（Title. Proceedings.），并跳过开头的多余空格
        char *rest = dot2 + 1;
        while (*rest == ' ' || *rest == '\t')
        {
            rest++;
        }

        // ================= 处理作者信息 =================
        // 将逗号扩充为 " , " 以便当作独立的 token 被切割
        char padded_authors[2048] = {0};
        int p_idx = 0;
        for (int i = 0; raw_authors[i] != '\0'; i++)
        {
            if (raw_authors[i] == ',')
            {
                padded_authors[p_idx++] = ' ';
                padded_authors[p_idx++] = ',';
                padded_authors[p_idx++] = ' ';
            }
            else
            {
                padded_authors[p_idx++] = raw_authors[i];
            }
        }

        char authors[50][200] = {0}; // 存储每位整理好的作者名字
        int auth_cnt = 0;
        char cur_auth[200] = {0};

        // 以空格和制表符作为分隔符切分单词
        char *token = strtok(padded_authors, " \t");
        while (token)
        {
            // 如果遇到分隔符（逗号 或 and）
            if (strcmp(token, ",") == 0 || strcmp(token, "and") == 0)
            {
                if (strlen(cur_auth) > 0)
                {
                    strcpy(authors[auth_cnt++], cur_auth);
                    cur_auth[0] = '\0'; // 清空以记录下一位作者
                }
            }
            else
            {
                // 处理姓名单词的首字母大写
                token[0] = toupper(token[0]);
                for (int k = 1; token[k] != '\0'; k++)
                {
                    if (token[k - 1] == '-')
                    { // 连字符后的首字母也大写（如 Chen-Ning）
                        token[k] = toupper(token[k]);
                    }
                }

                // 拼接当前作者姓名部分
                if (strlen(cur_auth) > 0)
                    strcat(cur_auth, " ");
                strcat(cur_auth, token);
            }
            token = strtok(NULL, " \t");
        }
        // 把最后一个在缓存区里的作者保存下来
        if (strlen(cur_auth) > 0)
        {
            strcpy(authors[auth_cnt++], cur_auth);
        }

        // 按照规范格式组装所有的作者字符串
        char fmt_auths[1024] = {0};
        for (int i = 0; i < auth_cnt; i++)
        {
            if (i > 0)
            {
                if (i == auth_cnt - 1)
                {
                    strcat(fmt_auths, " and ");
                }
                else
                {
                    strcat(fmt_auths, ", ");
                }
            }
            strcat(fmt_auths, authors[i]);
        }
        // ==============================================

        // 录入结构体数组
        refs[count].input_id = count;
        refs[count].year = year;
        if (auth_cnt > 0)
        {
            strcpy(refs[count].first_author, authors[0]);
        }
        else
        {
            refs[count].first_author[0] = '\0';
        }

        // 按照 Authors. Year. Title. Proceedings. 的格式拼装好 (此时不含ID)
        sprintf(refs[count].formatted_str, "%s. %d. %s", fmt_auths, year, rest);

        count++;
    }
    qsort(refs, count, sizeof(Reference), compare);
    for (int i = 0; i < count; i++)
    {
        printf("[%d] %s\n", i + 1, refs[i].formatted_str);
    }

    return 0;
}