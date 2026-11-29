#include "push_swap.h"

float   disorder(t_stack *a)
{
    t_stack *i;
    t_stack *j;
    float mstk;
    float total;

    mstk = 0;
    total = 0;
    i = a;
    while (i)
    {
        j = i->next;
        while (j)
        {
            if (i->val > j->val)
                mstk++;
            total++;
            j = j->next;
        }
        i = i->next;
    }
    return (mstk / total);
}

void    adptsort(t_stack **a, t_stack **b)
{
    float flag;

    flag = disorder(*a);
    if (flag < 0.2)
        n2sort(a, b);
    else if (flag >= 0.2 && flag < 0.5)
        chunk_sort(a, b);
    else   
        quick_sort_a(a, b, stack_len(*a));
}