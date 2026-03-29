#include <stdio.h>
#include <string.h>
#include <stdlib.h>


int main() {
    char s[1000][101];
    int cnt = 0;
    char curr[101];
    while (scanf("%s",curr)!=EOF) {
        int len = strlen(curr);
        // printf("len=%d\n",len);
        int is_duplicate = 0; 
        for (int i = 0; i < cnt; i++) {
            if (strcmp(curr, s[i]) == 0) {
                is_duplicate = 1;
                break;
            }
        }
        if (is_duplicate) {
            printf("Not Applicable\n");
        } else {
            printf("Delicious!\n");
                strcpy(s[cnt++], curr);
        }
    }

    return 0;
}