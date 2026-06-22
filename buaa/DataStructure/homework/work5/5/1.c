#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Huffman树节点定义
typedef struct Node {
    int weight;
    unsigned char ch;
    int is_leaf;
    struct Node *left, *right;
} Node;

// Huffman编码定义
typedef struct {
    unsigned char len;
    unsigned char bits[256];
} Code;

Code codes[256];
int freq[256] = {0};

// 检查文件扩展名
int check_ext(const char* name, const char* ext) {
    int len_n = strlen(name);
    int len_e = strlen(ext);
    if(len_n < len_e) return 0;
    return strcmp(name + len_n - len_e, ext) == 0;
}

// 递归遍历Huffman树生成编码 (左0右1)
void build_codes(Node* node, unsigned char* current_code, int len) {
    if(node->is_leaf) {
        codes[node->ch].len = len;
        memcpy(codes[node->ch].bits, current_code, len);
        return;
    }
    current_code[len] = 0;
    build_codes(node->left, current_code, len + 1);
    current_code[len] = 1;
    build_codes(node->right, current_code, len + 1);
}

// 压缩文件
void compress_file(const char* filename) {
    freq[0] = 1; // 假定的结束符ASCII为0
    
    FILE* in = fopen(filename, "rb");
    if(!in) {
        printf("Cannot open file %s\n", filename);
        return;
    }
    int ch;
    while((ch = fgetc(in)) != EOF) {
        freq[ch]++;
    }
    fclose(in);

    Node* nodes[256];
    int num_nodes = 0;
    
    // 初始化叶子节点
    for(int i = 0; i < 256; i++) {
        if(freq[i] > 0) {
            Node* n = (Node*)malloc(sizeof(Node));
            n->weight = freq[i];
            n->ch = i;
            n->is_leaf = 1;
            n->left = n->right = NULL;
            nodes[num_nodes++] = n;
        }
    }

    // 初始排序：频率由小至大，若频率相同则按ASCII码由小至大
    for(int i = 0; i < num_nodes - 1; i++) {
        for(int j = i + 1; j < num_nodes; j++) {
            int swap = 0;
            if(nodes[j]->weight < nodes[i]->weight) {
                swap = 1;
            } else if(nodes[j]->weight == nodes[i]->weight) {
                if(nodes[j]->ch < nodes[i]->ch) swap = 1;
            }
            if(swap) {
                Node* tmp = nodes[i];
                nodes[i] = nodes[j];
                nodes[j] = tmp;
            }
        }
    }

    // 构建Huffman树 (结合节点稳定排序，遇到相同权重的插到其后)
    while(num_nodes > 1) {
        Node* left = nodes[0];
        Node* right = nodes[1];

        Node* parent = (Node*)malloc(sizeof(Node));
        parent->weight = left->weight + right->weight;
        parent->is_leaf = 0;
        parent->ch = 0; 
        parent->left = left;
        parent->right = right;

        for(int i = 2; i < num_nodes; i++) {
            nodes[i - 2] = nodes[i];
        }
        num_nodes -= 2;

        int insert_idx = num_nodes;
        for(int i = 0; i < num_nodes; i++) {
            if(nodes[i]->weight > parent->weight) {
                insert_idx = i;
                break;
            }
        }

        for(int i = num_nodes; i > insert_idx; i--) {
            nodes[i] = nodes[i - 1];
        }
        nodes[insert_idx] = parent;
        num_nodes++;
    }

    Node* root = nodes[0];
    unsigned char buf[256];
    if (num_nodes == 1) {
        codes[root->ch].len = 1;
        codes[root->ch].bits[0] = 0;
    } else {
        build_codes(root, buf, 0);
    }

    // 生成输出文件名 (.hzip)
    char out_name[1024];
    strcpy(out_name, filename);
    char* dot = strrchr(out_name, '.');
    if(dot) *dot = '\0';
    strcat(out_name, ".hzip");

    FILE* out = fopen(out_name, "wb");
    if(!out) return;

    // 输出第一部分：码表长度
    int N = 0;
    for(int i = 0; i < 256; i++) {
        if(freq[i] > 0) N++;
    }
    unsigned char n_out = (N == 256) ? 0 : N;
    fwrite(&n_out, 1, 1, out);

    // 输出第二部分：码表内容
    for(int i = 0; i < 256; i++) {
        if(freq[i] > 0) {
            unsigned char c = i;
            unsigned char len = codes[i].len;
            fwrite(&c, 1, 1, out);
            fwrite(&len, 1, 1, out);

            unsigned char b = 0;
            int bit_idx = 0;
            for(int j = 0; j < len; j++) {
                if(codes[i].bits[j]) b |= (1 << (7 - bit_idx));
                bit_idx++;
                if(bit_idx == 8) {
                    fwrite(&b, 1, 1, out);
                    b = 0; 
                    bit_idx = 0;
                }
            }
            if(bit_idx > 0) fwrite(&b, 1, 1, out); // 多余位补0
        }
    }

    // 输出第三部分：原文件压缩数据
    in = fopen(filename, "rb");
    unsigned char b = 0;
    int bit_idx = 0;
    while((ch = fgetc(in)) != EOF) {
        for(int j = 0; j < codes[ch].len; j++) {
            if(codes[ch].bits[j]) b |= (1 << (7 - bit_idx));
            bit_idx++;
            if(bit_idx == 8) {
                fwrite(&b, 1, 1, out);
                b = 0; 
                bit_idx = 0;
            }
        }
    }
    fclose(in);

    // 追加压缩文件的结束符（ASCII值为0）
    for(int j = 0; j < codes[0].len; j++) {
        if(codes[0].bits[j]) b |= (1 << (7 - bit_idx));
        bit_idx++;
        if(bit_idx == 8) {
            fwrite(&b, 1, 1, out);
            b = 0; 
            bit_idx = 0;
        }
    }
    
    // 清空最终未满的一字节缓冲
    if(bit_idx > 0) fwrite(&b, 1, 1, out);

    fclose(out);
}

// 解压文件
void decompress_file(const char* filename) {
    FILE* in = fopen(filename, "rb");
    if(!in) {
        printf("Cannot open file %s\n", filename);
        return;
    }

    // 读码表长度
    unsigned char n_out;
    if(fread(&n_out, 1, 1, in) != 1) {
        fclose(in);
        return;
    }
    int N = (n_out == 0) ? 256 : n_out;

    Node* root = (Node*)malloc(sizeof(Node));
    root->is_leaf = 0;
    root->left = root->right = NULL;

    // 读码表内容并重建树
    for(int i = 0; i < N; i++) {
        unsigned char ch, len;
        if(fread(&ch, 1, 1, in) != 1) break;
        if(fread(&len, 1, 1, in) != 1) break;

        int byte_len = (len + 7) / 8;
        unsigned char* buf = (unsigned char*)malloc(byte_len);
        if (byte_len > 0) fread(buf, 1, byte_len, in);

        unsigned char bits[256];
        for(int j = 0; j < len; j++) {
            int byte_i = j / 8;
            int bit_i = j % 8;
            bits[j] = (buf[byte_i] & (1 << (7 - bit_i))) ? 1 : 0;
        }
        free(buf);

        // 插入到树结构
        Node* curr = root;
        for(int j = 0; j < len; j++) {
            if(bits[j] == 0) {
                if(!curr->left) {
                    curr->left = (Node*)malloc(sizeof(Node));
                    curr->left->is_leaf = 0;
                    curr->left->left = curr->left->right = NULL;
                }
                curr = curr->left;
            } else {
                if(!curr->right) {
                    curr->right = (Node*)malloc(sizeof(Node));
                    curr->right->is_leaf = 0;
                    curr->right->left = curr->right->right = NULL;
                }
                curr = curr->right;
            }
        }
        curr->is_leaf = 1;
        curr->ch = ch;
    }

    // 生产解压文件名 (.txt)
    char out_name[1024];
    strcpy(out_name, filename);
    char* dot = strrchr(out_name, '.');
    if(dot) *dot = '\0';
    strcat(out_name, ".txt");

    FILE* out = fopen(out_name, "wb");
    if(!out) {
        fclose(in);
        return;
    }

    // 读取压缩正文解码
    Node* curr = root;
    unsigned char b;
    while(fread(&b, 1, 1, in) == 1) {
        for(int i = 0; i < 8; i++) {
            int bit = (b & (1 << (7 - i))) ? 1 : 0;
            if(bit == 0) curr = curr->left;
            else curr = curr->right;

            if(curr && curr->is_leaf) {
                if(curr->ch == 0) {
                    // 遇到结束符ASCII码 0，直接终止解码
                    goto end_decode;
                }
                fputc(curr->ch, out);
                curr = root;
            }
        }
    }

end_decode:
    fclose(in);
    fclose(out);
}

// 主函数解析处理
int main(int argc, char* argv[]) {
    // 错误处理1: 参数个数错误
    if(argc <= 1 || argc > 3) {
        printf("Usage: hzip.exe [-u] <filename>\n");
        return 0;
    }

    if(argc == 2) {
        // 压缩模式
        if(!check_ext(argv[1], ".txt")) {
            printf("File extension error!\n");
            return 0;
        }
        compress_file(argv[1]);
    } else if(argc == 3) {
        // 验证是否携带 -u 参数或是否写错
        if(strcmp(argv[1], "-u") == 0) {
            // 解压模式
            if(!check_ext(argv[2], ".hzip")) {
                printf("File extension error!\n");
                return 0;
            }
            decompress_file(argv[2]);
        } else {
            // 错误处理2: 参数格式错误
            printf("Usage: hzip.exe [-u] <filename>\n");
            return 0;
        }
    }

    return 0;
}