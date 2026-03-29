#include <stdio.h>
#include <stdlib.h>
struct node
{
    int n;
    struct node *link;
};

int main()
{
    int n;
    struct node *list = NULL, *tail, *q;

    scanf("%d", &n);
    while (n != -1)
    {
        q = (struct node *)malloc(sizeof(struct node));
        q->n = n;
        q->link = list;
        if (list == NULL)
            list = q;
        else
            tail->link = q;
        tail = q;
        scanf("%d", &n);
    }
    //
    tail->link = list;
    struct node *tmp = list,*last = tail;
    int cnt = 0;
    while (tmp->link != tmp)
    {
        cnt++;
        if (cnt % 2)
        {
            last->link = tmp->link;
            printf("%d ",tmp->n);
        }
        else
            last = tmp;
        tmp = tmp->link;
    }
    printf("%d",tmp->n);
    //
    return 0;
}