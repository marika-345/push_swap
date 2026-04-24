/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgumberi <mgumberi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 12:00:00 by mgumberi          #+#    #+#             */
/*   Updated: 2025/02/25 12:00:00 by mgumberi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	has_duplicates(t_stack *stack, int value)
{
	while (stack)
	{
		if (stack->value == value)
			return (1);
		stack = stack->next;
	}
	return (0);
}

static void	free_split_arr(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

static int	add_number(t_stack **stack_a, char *str)
{
	long	nb;

	if (!is_valid_int_str(str))
		return (0);
	nb = ft_atol(str);
	if (nb > INT_MAX || nb < INT_MIN)
		return (0);
	if (has_duplicates(*stack_a, (int)nb))
		return (0);
	stack_add_bottom(stack_a, stack_new((int)nb));
	return (1);
}

static void	process_split(t_stack **stack_a, char **args)
{
	int	j;

	j = 0;
	while (args[j])
	{
		if (!add_number(stack_a, args[j]))
		{
			free_split_arr(args);
			error_exit(stack_a, NULL);
		}
		j++;
	}
	free_split_arr(args);
}

t_stack	*parse_args(int argc, char **argv)
{
	t_stack	*stack_a;
	char	**args;
	int		i;

	stack_a = NULL;
	i = 1;
	while (i < argc)
	{
		args = ft_split(argv[i], ' ');
		if (!args || !args[0])
		{
			if (args)
				free_split_arr(args);
			error_exit(&stack_a, NULL);
		}
		process_split(&stack_a, args);
		i++;
	}
	return (stack_a);
}
