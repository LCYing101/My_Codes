#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TEXT_LEN 2001
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LEN 51

// 将字符串转换为小写（用于比较）
void toLowerString(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

// 检查从position开始是否匹配关键词（忽略大小写）
int isMatch(const char *text, const char *keyword, int pos, int textLen, int keywordLen) {
    if (pos + keywordLen > textLen) {
        return 0;
    }
    
    for (int i = 0; i < keywordLen; i++) {
        if (tolower(text[pos + i]) != keyword[i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char text[MAX_TEXT_LEN];
    char keywords[MAX_KEYWORDS][MAX_KEYWORD_LEN];
    int n;
    int textLen;
    
    // 读取输入
    fgets(text, MAX_TEXT_LEN, stdin);
    text[strcspn(text, "\n")] = '\0'; // 移除换行符
    
    scanf("%d", &n);
    getchar(); // 消耗换行符
    
    for (int i = 0; i < n; i++) {
        fgets(keywords[i], MAX_KEYWORD_LEN, stdin);
        keywords[i][strcspn(keywords[i], "\n")] = '\0'; // 移除换行符
    }
    
    textLen = strlen(text);
    
    // 创建标记数组，标记需要替换的位置
    int *replaceFlag = (int *)calloc(textLen, sizeof(int));
    if (replaceFlag == NULL) {
        fprintf(stderr, "内存分配失败\n");
        return 1;
    }
    
    // 遍历所有关键词进行匹配
    for (int k = 0; k < n; k++) {
        int keywordLen = strlen(keywords[k]);
        
        // 在文本中查找该关键词的所有出现位置
        for (int i = 0; i <= textLen - keywordLen; i++) {
            if (isMatch(text, keywords[k], i, textLen, keywordLen)) {
                // 标记这个区域需要替换
                for (int j = i; j < i + keywordLen; j++) {
                    replaceFlag[j] = 1;
                }
            }
        }
    }
    
    // 构建结果字符串
    char result[MAX_TEXT_LEN];
    int resultIndex = 0;
    
    for (int i = 0; i < textLen; i++) {
        if (replaceFlag[i]) {
            result[resultIndex++] = '*';
        } else {
            result[resultIndex++] = text[i];
        }
    }
    result[resultIndex] = '\0';
    
    // 输出结果
    printf("%s\n", result);
    
    free(replaceFlag);
    return 0;
}