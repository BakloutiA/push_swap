#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include <stdbool.h>

typedef struct s_node
{
	int				value;
	int				index;
	int				current_pos;
	int				push_cost;
	bool			above_median;
	bool			cheapest;
	struct s_node	*target;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

/* --- Operations --- */
void	pa(t_node **a, t_node **b);
void	pb(t_node **b, t_node **a);
void	sa(t_node **a);
void	sb(t_node **b);
void	ss(t_node **a, t_node **b);
void	ra(t_node **a);
void	rb(t_node **b);
void	rr(t_node **a, t_node **b);
void	rra(t_node **a);
void	rrb(t_node **b);
void	rrr(t_node **a, t_node **b);

/* --- Parsing & Utils --- */
int		parse_input(t_node **stack_a, int argc, char **argv);
int		add_node_back(t_node **stack, int value);
bool	has_duplicates(t_node *stack);
int		is_numeric(char *str);
void	free_stack(t_node **stack);
int		stack_size(t_node *stack);
t_node	*find_last_node(t_node *stack);
t_node	*find_min(t_node *stack);
t_node	*find_max(t_node *stack);
bool	is_sorted(t_node *stack);

/* --- Sorting Algorithms --- */
void	sort_three(t_node **a);
void	sort_five(t_node **a, t_node **b);
void	big_sort(t_node **a, t_node **b);

/* --- Turk Algorithm Helpers --- */
void	set_current_pos(t_node *stack);
void	set_target_a(t_node *a, t_node *b);
void	set_target_b(t_node *a, t_node *b);
void	cost_analysis_a(t_node *a, int size_a, int size_b);
void	set_cheapest(t_node *stack);
t_node	*get_cheapest(t_node *stack);
void	prep_for_push(t_node **stack, t_node *top_node, char name);
void	rotate_both(t_node **a, t_node **b, t_node *cheapest);
void	rev_rotate_both(t_node **a, t_node **b, t_node *cheapest);
void	min_on_top(t_node **a);

/* --- Libft (Internal) --- */
size_t	ft_strlen(const char *s);
char	**ft_split(char const *s, char c);
long	ft_atol(const char *str);

#endif
