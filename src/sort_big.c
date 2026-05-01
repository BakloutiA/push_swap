#include "push_swap.h"

/* Sets current_pos and above_median for every node in a stack */
void	set_current_pos(t_node *stack)
{
	int	i;
	int	median;
	int	size;

	if (!stack)
		return ;
	size = stack_size(stack);
	median = size / 2;
	i = 0;
	while (stack)
	{
		stack->current_pos = i;
		if (i <= median)
			stack->above_median = true;
		else
			stack->above_median = false;
		stack = stack->next;
		i++;
	}
}

/*
** For each node in A, find its target in B.
** B is sorted descending, so target is the closest smaller value.
** If no smaller value exists, target is the max of B.
*/
void	set_target_a(t_node *a, t_node *b)
{
	t_node	*current_b;
	t_node	*target_node;
	long	best_match;

	while (a)
	{
		best_match = LONG_MIN;
		current_b = b;
		target_node = NULL;
		while (current_b)
		{
			if (current_b->value < a->value && current_b->value > best_match)
			{
				best_match = current_b->value;
				target_node = current_b;
			}
			current_b = current_b->next;
		}
		if (best_match == LONG_MIN)
			a->target = find_max(b);
		else
			a->target = target_node;
		a = a->next;
	}
}

/*
** For each node in B, find its target in A.
** A is sorted ascending, so target is the closest larger value.
** If no larger value exists, target is the min of A.
*/
void	set_target_b(t_node *a, t_node *b)
{
	t_node	*current_a;
	t_node	*target_node;
	long	best_match;

	while (b)
	{
		best_match = LONG_MAX;
		current_a = a;
		target_node = NULL;
		while (current_a)
		{
			if (current_a->value > b->value && current_a->value < best_match)
			{
				best_match = current_a->value;
				target_node = current_a;
			}
			current_a = current_a->next;
		}
		if (best_match == LONG_MAX)
			b->target = find_min(a);
		else
			b->target = target_node;
		b = b->next;
	}
}

/* Calculate push cost for every node in A */
void	cost_analysis_a(t_node *a, int size_a, int size_b)
{
	while (a)
	{
		a->push_cost = a->current_pos;
		if (!a->above_median)
			a->push_cost = size_a - a->current_pos;
		if (a->target && a->target->above_median)
			a->push_cost += a->target->current_pos;
		else if (a->target)
			a->push_cost += size_b - a->target->current_pos;
		a = a->next;
	}
}

/* Mark the single cheapest node */
void	set_cheapest(t_node *a)
{
	t_node	*cheapest_node;
	int		cheapest_cost;

	if (!a)
		return ;
	cheapest_cost = INT_MAX;
	cheapest_node = NULL;
	while (a)
	{
		a->cheapest = false;
		if (a->push_cost < cheapest_cost)
		{
			cheapest_cost = a->push_cost;
			cheapest_node = a;
		}
		a = a->next;
	}
	if (cheapest_node)
		cheapest_node->cheapest = true;
}

/* Returns the node flagged as cheapest */
t_node	*get_cheapest(t_node *stack)
{
	while (stack)
	{
		if (stack->cheapest)
			return (stack);
		stack = stack->next;
	}
	return (NULL);
}

/* Initialise all metadata for nodes in A (before pushing to B) */
void	init_nodes_a(t_node *a, t_node *b)
{
	set_current_pos(a);
	set_current_pos(b);
	set_target_a(a, b);
	cost_analysis_a(a, stack_size(a), stack_size(b));
	set_cheapest(a);
}

/* Initialise all metadata for nodes in B (before pushing back to A) */
void	init_nodes_b(t_node *a, t_node *b)
{
	set_current_pos(a);
	set_current_pos(b);
	set_target_b(a, b);
}

/* Rotate both stacks simultaneously until cheapest and its target are on top */
void	rotate_both(t_node **a, t_node **b, t_node *cheapest)
{
	while (*a != cheapest && *b != cheapest->target)
		rr(a, b);
	set_current_pos(*a);
	set_current_pos(*b);
}

/* Reverse rotate both stacks simultaneously */
void	rev_rotate_both(t_node **a, t_node **b, t_node *cheapest)
{
	while (*a != cheapest && *b != cheapest->target)
		rrr(a, b);
	set_current_pos(*a);
	set_current_pos(*b);
}

/* Rotate or reverse-rotate a single stack to bring 'node' to the top */
void	prep_for_push(t_node **stack, t_node *node, char name)
{
	while (*stack != node)
	{
		if (name == 'a')
		{
			if (node->above_median)
				ra(stack);
			else
				rra(stack);
		}
		else
		{
			if (node->above_median)
				rb(stack);
			else
				rrb(stack);
		}
	}
}

/* Find cheapest node and move it from A to B */
void	move_a_to_b(t_node **a, t_node **b)
{
	t_node	*cheapest_node;

	cheapest_node = get_cheapest(*a);
	if (!cheapest_node)
		return ;
	if (cheapest_node->above_median && cheapest_node->target->above_median)
		rotate_both(a, b, cheapest_node);
	else if (!cheapest_node->above_median && !cheapest_node->target->above_median)
		rev_rotate_both(a, b, cheapest_node);
	prep_for_push(a, cheapest_node, 'a');
	prep_for_push(b, cheapest_node->target, 'b');
	pb(b, a);
}

/* Move top of B to its correct position in A */
void	move_b_to_a(t_node **a, t_node **b)
{
	prep_for_push(a, (*b)->target, 'a');
	pa(a, b);
}

/* Rotate A so that the minimum value is on top */
void	min_on_top(t_node **a)
{
	t_node	*min;

	min = find_min(*a);
	while (*a != min)
	{
		if (min->above_median)
			ra(a);
		else
			rra(a);
	}
}

/* Main big sort using a Turk algorithm approach */
void	big_sort(t_node **a, t_node **b)
{
	int	len_a;

	len_a = stack_size(*a);
	if (len_a-- > 3 && !is_sorted(*a))
		pb(b, a);
	if (len_a-- > 3 && !is_sorted(*a))
		pb(b, a);
	while (len_a-- > 3 && !is_sorted(*a))
	{
		init_nodes_a(*a, *b);
		move_a_to_b(a, b);
	}
	sort_three(a);
	while (*b)
	{
		init_nodes_b(*a, *b);
		move_b_to_a(a, b);
	}
	set_current_pos(*a);
	min_on_top(a);
}
