// 文件压缩-Huffman实现
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXSIZE 32

struct tnode
{ // Huffman树结构
	char c;
	int weight; // 树节点权重，叶节点为字符和它的出现次数
	struct tnode *left, *right;
};
int Ccount[128] = {0};			  // 存放每个字符的出现次数，如Ccount[i]表示ASCII值为i的字符出现次数
struct tnode *Root = NULL;		  // Huffman树的根节点
char HCode[128][MAXSIZE] = {{0}}; // 字符的Huffman编码，如HCode['a']为字符a的Huffman编码（字符串形式）
int Step = 0;					  // 实验步骤
FILE *Src, *Obj;

void statCount();	// 步骤1：统计文件中字符频率
void createHTree(); // 步骤2：创建一个Huffman树，根节点为Root
void makeHCode();	// 步骤3：根据Huffman树生成Huffman编码
void atoHZIP();		// 步骤4：根据Huffman编码将指定ASCII码文本文件转换成Huffman码文件

void print1();				  // 输出步骤1的结果
void print2(struct tnode *p); // 输出步骤2的结果
void print3();				  // 输出步骤3的结果
void print4();				  // 输出步骤4的结果

int main()
{
	if ((Src = fopen("input.txt", "r")) == NULL)
	{
		fprintf(stderr, "%s open failed!\n", "input.txt");
		return 1;
	}
	if ((Obj = fopen("output.txt", "w")) == NULL)
	{
		fprintf(stderr, "%s open failed!\n", "output.txt");
		return 1;
	}
	scanf("%d", &Step); // 输入当前实验步骤

	statCount();						   // 实验步骤1：统计文件中字符出现次数（频率）
	(Step == 1) ? print1() : 1;			   // 输出实验步骤1结果
	createHTree();						   // 实验步骤2：依据字符频率生成相应的Huffman树
	(Step == 2) ? print2(Root) : 2;		   // 输出实验步骤2结果
	makeHCode();						   // 实验步骤3：依据Root为树的根的Huffman树生成相应Huffman编码
	(Step == 3) ? print3() : 3;			   // 输出实验步骤3结果
	(Step >= 4) ? atoHZIP(), print4() : 4; // 实验步骤4：据Huffman编码生成压缩文件，并输出实验步骤4结果

	fclose(Src);
	fclose(Obj);
	return 0;
}

// 【实验步骤1】开始
void statCount()
{
	Ccount[0] = 1;
	char s[10000];
	while (fgets(s, 9999, Src))
	{
		int len = strlen(s);
		for (int i = 0; i < len; i++)
		{
			if (s[i] == '\n')
				continue;
			Ccount[s[i]]++;
		}
	}
}

// 【实验步骤1】结束

// 【实验步骤2】开始
#define MAXN 1e6 + 5
typedef struct tnode tnode;
int cmp(const void *a, const void *b)
{
	tnode *ta = *(tnode **)a, *tb = *(tnode **)b;
	if (ta->weight != tb->weight)
		return ta->weight > tb->weight ? 1 : -1;
	if (ta->c != tb->c)
		return ta->c > tb->c ? 1 : -1;
	return 0;
}
void createHTree()
{
	// print1();
	tnode *F[130], *tmp;
	int cnt = 0;
	for (int i = 0; i < 128; i++)
	{
		if (!Ccount[i])
			continue;
		tmp = (tnode *)malloc(sizeof(tnode));
		tmp->c = i, tmp->left = tmp->right = NULL, tmp->weight = Ccount[i];
		F[cnt++] = tmp;
	}
	// 0 ~ cnt-1
	qsort(F, cnt, sizeof(tnode *), cmp);
	while (cnt > 1)
	{
		struct tnode *T_prime = (struct tnode *)malloc(sizeof(struct tnode));
		T_prime->left = F[0], T_prime->right = F[1];
		T_prime->weight = F[0]->weight + F[1]->weight;
		T_prime->c = 255;
		int insert_pos = 2;
		while (insert_pos < cnt && F[insert_pos]->weight <= T_prime->weight)
		{
			insert_pos++;
		}
		for (int i = 2; i < insert_pos; i++)
		{
			F[i - 2] = F[i];
		}
		F[insert_pos - 2] = T_prime;
		for (int i = insert_pos; i < cnt; i++)
		{
			F[i - 1] = F[i];
		}

		cnt--;
	}
	Root = F[0];
}

// 【实验步骤2】结束

// 【实验步骤3】开始
void visit(tnode *a, char tmp[])
{
	if (!a->left)
	{
		strcpy(HCode[a->c], tmp);
		return;
	}
	int len = strlen(tmp);
	tmp[len] = '0', tmp[len + 1] = '\0';
	visit(a->left, tmp);
	tmp[len] = '1';
	visit(a->right, tmp);
	tmp[len] = '\0';
}
void makeHCode()
{
	char tmp[1000] = "";
	visit(Root, tmp);
	// 前序遍历 如果遇到叶节点 得到Huffman编码
	// 左子树0 右子树1
}

// 【实验步骤3】结束

//【实验步骤4】开始
void atoHZIP()
{
    int c;
    unsigned char out_byte = 0; // 缓存字节
    int bit_count = 0;          // 记录缓存了多少位
    char *p;
    rewind(Src);
    while ((c = fgetc(Src)) != EOF)
    {
        p = HCode[c];
        if (p == NULL) continue;

        while (*p != '\0')
        {
            out_byte <<= 1;      // 左移一位腾出空间
            if (*p == '1') out_byte |= 1;
            bit_count++;

            if (bit_count == 8)  // 凑满一个字节
            {
                fputc(out_byte, Obj);
                printf("%x", out_byte); // 题目要求用 %x 输出
                out_byte = 0;
                bit_count = 0;
            }
            p++;
        }
    }
    p = HCode[0];
    if (p != NULL)
    {
        while (*p != '\0')
        {
            out_byte <<= 1;
            if (*p == '1') out_byte |= 1;
            bit_count++;

            if (bit_count == 8)
            {
                fputc(out_byte, Obj);
                printf("%x", out_byte);
                out_byte = 0;
                bit_count = 0;
            }
            p++;
        }
    }
    if (bit_count > 0)
    {
        out_byte <<= (8 - bit_count); 
        fputc(out_byte, Obj);
        printf("%x", out_byte);
    }
}
//【实验步骤4】结束

void print1()
{
	int i;
	printf("NUL:1\n");
	for (i = 1; i < 128; i++)
		if (Ccount[i] > 0)
			printf("%c:%d\n", i, Ccount[i]);
}

void print2(struct tnode *p)
{
	if (p != NULL)
	{
		if ((p->left == NULL) && (p->right == NULL))
			switch (p->c)
			{
			case 0:
				printf("NUL ");
				break;
			case ' ':
				printf("SP ");
				break;
			case '\t':
				printf("TAB ");
				break;
			case '\n':
				printf("CR ");
				break;
			default:
				printf("%c ", p->c);
				break;
			}
		print2(p->left);
		print2(p->right);
	}
}

void print3()
{
	int i;

	for (i = 0; i < 128; i++)
	{
		if (HCode[i][0] != 0)
		{
			switch (i)
			{
			case 0:
				printf("NUL:");
				break;
			case ' ':
				printf("SP:");
				break;
			case '\t':
				printf("TAB:");
				break;
			case '\n':
				printf("CR:");
				break;
			default:
				printf("%c:", i);
				break;
			}
			printf("%s\n", HCode[i]);
		}
	}
}

void print4()
{
	long int in_size, out_size;

	fseek(Src, 0, SEEK_END);
	fseek(Obj, 0, SEEK_END);
	in_size = ftell(Src);
	out_size = ftell(Obj);

	printf("\n原文件大小：%ldB\n", in_size);
	printf("压缩后文件大小：%ldB\n", out_size);
	printf("压缩率：%.2f%%\n", (float)(in_size - out_size) * 100 / in_size);
}