#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define NHASH 3001
#define MULT 37

unsigned int hash(char *str) {
    unsigned int h = 0;
    char *p;
    for (p = str; *p != '\0'; p++)
        h = MULT * h + *p;
    return h % NHASH;
}

// 简化为单向链表即可满足题意
typedef struct Node {
    struct Node *next;
    char s[20];
} Node;

Node *list[NHASH + 5];
char dic[3505][20];
int idx[26] = {0}; 
int idx_len[26] = {0};
int WORD_CNT = 0;

void solve() {
    FILE *fin = fopen("dictionary3000.txt", "r");
    if (!fin) {
        printf("Error: dictionary3000.txt not found.\n");
        return;
    }

    // 1. 动态读取字典文件
    while (fscanf(fin, "%s", dic[WORD_CNT + 1]) != EOF) {
        WORD_CNT++;
    }
    fclose(fin);

    // 初始化哈希表指针
    for (int i = 0; i < NHASH; i++) {
        list[i] = NULL;
    }

    // 2. 预处理：构建哈希表与索引表
    for (int i = 1; i <= WORD_CNT; i++) {
        // 构建索引表（安全映射：0-25 代表 a-z）
        int c = dic[i][0] - 'a';
        if (idx[c] == 0) idx[c] = i; // 记录第一次出现的起始位置
        idx_len[c]++;                // 累计个数

        // 构建哈希表
        unsigned int ha = hash(dic[i]);
        Node *tt = (Node *)malloc(sizeof(Node));
        strcpy(tt->s, dic[i]);
        tt->next = NULL;

        if (list[ha] == NULL) {
            list[ha] = tt;
        } else {
            // 因为原数组已经按字典序排好，直接追加到链表尾部，天然保持字典序
            Node *ptr = list[ha];
            while (ptr->next != NULL) {
                ptr = ptr->next;
            }
            ptr->next = tt;
        }
    }

    char tmp[20];
    int way;

    // 3. 循环读取查询要求
    while (scanf("%s %d", tmp, &way) != EOF) {
        bool find = 0;
        int cmp_cnt = 0;

        if (way == 1) { 
            // 顺序查找
            for (int i = 1; i <= WORD_CNT; i++) {
                cmp_cnt++;
                int cmp = strcmp(dic[i], tmp);
                if (cmp == 0) {
                    find = 1; 
                    break;
                } else if (cmp > 0) {
                    break; // 遇到第一个比待查找单词大的，提前终止
                }
            }
        } 
        else if (way == 2) { 
            // 标准折半查找
            int l = 1, r = WORD_CNT;
            while (l <= r) {
                cmp_cnt++;
                int mid = (l + r) >> 1;
                int cmp = strcmp(dic[mid], tmp);
                if (cmp == 0) {
                    find = 1; 
                    break;
                } else if (cmp > 0) {
                    r = mid - 1; // 字典中间的词比目标大，往左找
                } else {
                    l = mid + 1; // 字典中间的词比目标小，往右找
                }
            }
        } 
        else if (way == 3) { 
            // 索引折半查找
            int c = tmp[0] - 'a';
            int l = idx[c];
            int r = l + idx_len[c] - 1;
            
            // 如果该字母开头的单词存在，才进行折半查找
            if (idx_len[c] > 0) {
                while (l <= r) {
                    cmp_cnt++;
                    int mid = (l + r) >> 1;
                    int cmp = strcmp(dic[mid], tmp);
                    if (cmp == 0) {
                        find = 1; 
                        break;
                    } else if (cmp > 0) {
                        r = mid - 1;
                    } else {
                        l = mid + 1;
                    }
                }
            }
        } 
        else if (way == 4) { 
            // 哈希查找
            unsigned int ha = hash(tmp);
            Node *ptr = list[ha];
            while (ptr != NULL) {
                cmp_cnt++;
                int cmp = strcmp(ptr->s, tmp);
                if (cmp == 0) {
                    find = 1; 
                    break;
                } else if (cmp > 0) {
                    break; // 因为链表有序，遇到比目标大的词提前终止
                }
                ptr = ptr->next;
            }
        }

        printf("%d %d\n", find, cmp_cnt);
    }
}

int main() {
    solve();
    return 0;
}