#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#define int long long
typedef struct NODE
{
    int num;
    int times;
    struct NODE *next;
} node;

// 1. 修改为 long long 以防比较次数溢出
long long total_cmp = 0;

void find_move(node **head, int num)
{
    if(*head == NULL)
    {
        node *newnode = (node*)malloc(sizeof(node));
        newnode->num = num;
        newnode->times = 1;
        *head = newnode;
        newnode->next = NULL;
        return;
    }

    node *p = *head;
    node *prev = NULL;

    while(p != NULL)
    {
        total_cmp++;

        if(p->num == num)
        {
            p->times++;
            if(prev != NULL)
            {
                prev->next = p->next;
                p->next = *head;
                *head = p;
            }
            return;
        }
        prev = p;
        p = p->next; //没找到继续找
    }
    
    // 没找到
    node *newnode = (node*)malloc(sizeof(node));
    newnode->num = num;
    newnode->times = 1;
    prev->next = newnode;
    newnode->next = NULL;
}

// 修改了函数名使之更加规范
void print_top_five(node *head) 
{
    int count = 0;
    node *p = head;
    while(p != NULL && count < 5)
    {
        printf("%lld %lld\n", p->num, p->times);
        p = p->next;
        count++;
    }
}

signed main()
{
    int n, num;
    node *head = NULL;
    scanf("%lld", &n);

    for(int i = 0; i < n; i++)
    {
        scanf("%lld", &num);
        find_move(&head, num);
    }

    // 2. 匹配了 long long 对应的 %lld
    printf("%lld\n", total_cmp); 
    print_top_five(head);

    // 3. 补充了良好的习惯：释放链表内存
    node *curr = head;
    node *temp;
    while(curr != NULL)
    {
        temp = curr;
        curr = curr->next;
        free(temp);
    }

    return 0;
}