#include "push_swap.h"

int ft_almost_sqrt(int nbr)
{
    long i;

    if (nbr == 0)
        return (0);
    i = 1;
    while (i * i <= (long)nbr)
    {
        if ((i + 1) * (i + 1) > (long)nbr)
            return ((int)i);
        i++;
    }
    return ((int)i);
}
int the_next_min(t_stack *a, long prev_min)
{
    t_stack *tmp;
    long min;

    min = prev_min;
    tmp = a;
    while (tmp)
    {
        if (min == prev_min && (long)(tmp->val) > prev_min)
        {
            min = (long)(tmp->val);
            break ;
        }
        tmp = tmp->next;
    }
    while (a)
    {
        if (min > (long)(a->val) && (long)(a->val) > prev_min)
            min = (long)(a->val);
        a = a->next;
    }
    return ((int)min);
}

int *the_small_chunk(t_stack **a, int chunk_size)
{
    int *tab = malloc(sizeof(int) * chunk_size);
    int i = 0;

    if (!tab)
        return (NULL);
    while (i < chunk_size)
    {
        if (i == 0)
            tab[i] = the_next_min(*a, LONG_MIN);
        else
            tab[i] = the_next_min(*a, (long)tab[i - 1]);
        i++;
    }
    return (tab);
}

int in_tab(int *tab, int size, int nbr)
{
    int i = 0;

    while (i < size)
    {
        if (tab[i] == nbr)
            return (1);
        i++;
    }
    return (0);
}

void    chunk_a(t_stack **a, t_stack **b, int chunk_size)
{
    int *small_chunk_in_a;
    int a_len = stack_len(*a);

    if (a_len < chunk_size)
    {
        sort_in_a(a, b, a_len);
        return ;
    }
    small_chunk_in_a = the_small_chunk(a, chunk_size);
    if (!small_chunk_in_a)
        return ;  ////////////////////////////////////hadel malloc fail
    while (a_len-- > 0)
    {
        if (in_tab(small_chunk_in_a, chunk_size, (*a)->val))
        {
            pb(a, b);
            ft_printf("pb\n");
        }
        else
        {
            ra(a);
            ft_printf("ra\n");
        }
    }
    free(small_chunk_in_a);
    chunk_a(a, b, chunk_size);
    if (stack_len(*b) < chunk_size)
    {
        sort_in_b(a, b, stack_len(*b)); 
        return ;
    }   
    sort_in_b(a, b, chunk_size);
}

int max_in_range(t_stack *b, int range)
{
    int max;
    int i;

    max = b->val;
    i = 0;
    while (i < range)
    {
        if (b->val > max)
            max = b->val;
        i++;
        b = b->next;
    }
    return (max);
}

void    sort_in_b(t_stack **a, t_stack **b, int chunk_size)
{
    int pushed;
    int rotate;
    int i;

    if (chunk_size == 0)
        return ;
    i = 0;
    pushed = 0;
    while (i < chunk_size)
    {
        rotate = 0;
        while ((*b)->val != max_in_range(*b, chunk_size - pushed))
        {
            rb(b);
            ft_printf("rb\n");
            rotate++;
        }
        pa(a, b);
        ft_printf("pa\n");
        pushed++;
        while (rotate-- > 0)
        {
            rrb(b);
            ft_printf("rrb\n");
        }
        i++;
    }
}

int min_in_range(t_stack *a, int range)
{
    int min;
    int i;

    min = a->val;
    i = 0;
    while (i < range)
    {
        if (a->val < min)
            min = a->val;
        i++;
        a = a->next;
    }
    return (min);
}

void    sort_in_a(t_stack **a, t_stack **b, int chunk_size)
{
    int pushed;
    int rotate;
    int i;

    if (chunk_size == 0)
        return ;
    i = 0;
    pushed = 0;
    while (i < chunk_size)
    {
        rotate = 0;
        while ((*a)->val != min_in_range(*a, chunk_size - pushed))
        {
            ra(a);
            ft_printf("ra\n");
            rotate++;
        }
        pb(a, b);
        ft_printf("pa\n");
        pushed++;
        while (rotate-- > 0)
        {
            rra(a);
            ft_printf("rra\n");
        }
        i++;
    }
    while (pushed-- > 0)
    {
        pa(a, b);
        ft_printf("pa\n");
    }
}


void    chunk_sort(t_stack **a, t_stack **b)
{
    int a_len = stack_len(*a);
    int chunk_size = ft_almost_sqrt(a_len);
    if (a_len <= 5)
    {
        n2sort(a, b);
        return ;
    }
    // ft_printf("a_len == %d\nchunk_size == %d\n", a_len, chunk_size);
    chunk_a(a, b, chunk_size);
}