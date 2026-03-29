#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MEMORY_SIZE 65536

int main() {
    // 初始化内存带和数据指针
    unsigned char memory[MEMORY_SIZE] = {0};
    unsigned char *ptr = memory;
    char code[1030];
    if (fgets(code, sizeof(code), stdin) == NULL) {
        return 1;
    }
    size_t code_len = strlen(code);
    if (code_len > 0 && code[code_len - 1] == '\n') {
        code[code_len - 1] = '\0';
        code_len--;
    }
    int stack[1030];
    int P[1030];
    int s_top = -1;
    for (int i = 0; i < code_len; i++) {
        if (code[i] == '[') {
            stack[++s_top] = i;
        } else if (code[i] == ']') {
            if (s_top >= 0) {
                int start_index = stack[s_top--];
                P[start_index] = i;
                P[i] = start_index;
            }
        }
    }
    int ip = 0; 
    while (ip < code_len) {
        switch (code[ip]) {
            case '>': 
                ptr++;
                ip++;
                break;
                
            case '<': 
                ptr--;
                ip++;
                break;
                
            case '+': 
                (*ptr)++;
                ip++;
                break;
                
            case '-': 
                (*ptr)--;
                ip++;
                break;
                
            case '.': 
                putchar(*ptr);
                fflush(stdout);
                ip++;
                break;
                
            case ',': 
                *ptr = getchar();
                ip++;
                break;
                
            case '[': 
                if (*ptr == 0) {
                    ip = P[ip] + 1;
                } else {
                    ip++;
                }
                break;
                
            case ']': 
                if (*ptr != 0) {
                    ip = P[ip];
                } else {
                    ip++;
                }
                break;
            default:
                ip++;
                break;
        }
    }
    putchar('\n');
    return 0;
}