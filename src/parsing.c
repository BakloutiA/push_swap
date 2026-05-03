#include "push_swap.h"

int	is_numeric(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (0);
	if (str[i] == '+' || str[i] == '-')
	{
		i++;
		if (!str[i])
			return (0);
	}
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static void	free_split(char **split)
{
	int	i;

	i = 0;
	if (!split)
		return ;
	while (split[i])
		free(split[i++]);
	free(split);
}

static int	process_string(t_node **stack_a, char *str)
{
	char	**split;
	int		i;
	long	val;

	split = ft_split(str, ' ');
	if (!split)
		return (0);
	i = 0;
	while (split[i])
	{
		if (!is_numeric(split[i]))
			return (free_split(split), 0);
		val = ft_atol(split[i]);
		if (val > INT_MAX || val < INT_MIN)
			return (free_split(split), 0);
		if (!add_node_back(stack_a, (int)val))
			return (free_split(split), 0);
		i++;
	}
	free_split(split);
	return (1);
}

int	parse_input(t_node **stack_a, int argc, char **argv)
{
	int	i;

	i = 1;
	while (i < argc)
	{
		if (!process_string(stack_a, argv[i]))
			return (0);
		i++;
	}
	if (has_duplicates(*stack_a))
		return (0);
	return (1);
}
