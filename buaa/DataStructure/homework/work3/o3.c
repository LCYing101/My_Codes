#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define INF 2147483647
typedef long long ll;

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

typedef struct Node
{
    struct Node *next;
    int pos, val;
} node;

void solve()
{
    int n = qread();

    node *list = NULL, *tail = NULL, *q;
    for (int i = 1; i <= n; i++)
    {
        q = (node *)malloc(sizeof(node));
        q->pos = qread();
        q->val = qread();
        if (list == NULL)
        {
            list = tail = q;
            q->next = list;
        }
        else
        {
            tail->next = q;
            tail = q;
            q->next = list;
        }
    }

    int try;
    node *crt = list;
    while ((try = qread()) && try != -1)
    {
        if (crt == NULL)
            break;
        node *crt_prev = crt;
        while (crt_prev->next != crt)
        {
            crt_prev = crt_prev->next;
        }
        node *curr = crt;
        node *curr_prev = crt_prev;

        node *best = NULL;
        node *best_prev = NULL;
        int min_diff = INF;

        do
        {
            if (curr->val >= try)
            {
                if (curr->val - try < min_diff)
                {
                    min_diff = curr->val - try;
                    best = curr;
                    best_prev = curr_prev;
                }
            }
            curr_prev = curr;
            curr = curr->next;
        } while (curr != crt);

        if (best != NULL)
        {
            if (best->val == try)
            {
                best_prev->next = best->next;
                if (best == best->next)
                {
                    list = crt = NULL;
                }
                else
                {
                    if (best == list)
                        list = best->next;
                    crt = best->next;
                }
            }
            else
            {
                best->val -= try;
                crt = best;
            }
        }
    }
    
    if(crt == NULL) return;
    node *tmp = crt;
    do
    {
        printf("%d %d\n", tmp->pos, tmp->val);
        tmp = tmp->next;
    } while (tmp != crt);
}

int main()
{
    solve();
    return 0;
}