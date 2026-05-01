#include "push_swap.h"

/**
 * sort_three - Sorts exactly 3 numbers in Stack A using max 2 moves.
 */
void	sort_three(t_node **a)
{
	t_node	*max_node;

	if (is_sorted(*a))
		return ;
	max_node = find_max(*a);
	if (*a == max_node)
		ra(a);
	else if ((*a)->next == max_node)
		rra(a);
	if ((*a)->value > (*a)->next->value)
		sa(a);
}

/**
 * sort_five - Sorts 4 or 5 numbers. 
 * It pushes the smallest numbers to B until only 3 remain in A,
 * then calls sort_three and pushes back from B.
 */
void	sort_five(t_node **a, t_node **b)
{
	t_node	*min;

	while (stack_size(*a) > 3)
	{
		// We update positions to know if min is above/below median
		set_current_pos(*a);
		min = find_min(*a);
		
		// Move the min to the top using the most efficient direction
		while (*a != min)
		{
			if (min->above_median)
				ra(a);
			else
				rra(a);
		}
		pb(b, a);
	}
	sort_three(a);
	while (*b)
		pa(a, b);
}
