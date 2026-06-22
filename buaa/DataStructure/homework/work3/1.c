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
        q->link = NULL;

        if (list == NULL)
            list = q;
        else
            tail->link = q;
        tail = q;

        scanf("%d", &n);
    }

    while (list != NULL)
    {
        long long val = list->n, tt = val, cnt = 0, bint = 1;
        while (tt > 0)
            tt /= 10, cnt++, bint *= 10;
        for (int i = cnt; i > 0; i--)
        {
            bint /= 10;
            printf("%lld", val / bint);
            val -= val / bint * bint;
            cnt--;
            if (cnt && cnt % 3 == 0)
                putchar(',');
        }
        putchar(' ');
        list = list->link;
    }

    return 0;
}