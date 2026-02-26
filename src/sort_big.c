/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_big.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgumberi <mgumberi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 12:00:00 by mgumberi          #+#    #+#             */
/*   Updated: 2025/02/25 12:00:00 by mgumberi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static void	push_all_but_three(t_stack **stack_a, t_stack **stack_b)
{
	int	size;
	int	pushed;
	int	i;

	size = stack_size(*stack_a);
	pushed = 0;
	i = 0;
	while (size > 6 && i < size && pushed < size / 2)
	{
		if ((*stack_a)->index <= size / 2)
		{
			pb(stack_b, stack_a);
			if ((*stack_b)->index < size / 4)
				rb(stack_b);
			pushed++;
		}
		else
			ra(stack_a);
		i++;
	}
	while (stack_size(*stack_a) > 3)
		pb(stack_b, stack_a);
}

static void	shift_stack(t_stack **stack_a)
{
	int	min_pos;
	int	size;

	size = stack_size(*stack_a);
	min_pos = get_min_pos(*stack_a);
	if (min_pos <= size / 2)
	{
		while (min_pos > 0)
		{
			ra(stack_a);
			min_pos--;
		}
	}
	else
	{
		while (min_pos < size)
		{
			rra(stack_a);
			min_pos++;
		}
	}
}

void	sort_big(t_stack **stack_a, t_stack **stack_b)
{
	assign_index(*stack_a, stack_size(*stack_a));
	push_all_but_three(stack_a, stack_b);
	sort_three(stack_a);
	while (*stack_b)
	{
		get_target_pos(stack_a, stack_b);
		calc_cost(stack_a, stack_b);
		do_cheapest_move(stack_a, stack_b);
	}
	if (!is_sorted(*stack_a))
		shift_stack(stack_a);
}
