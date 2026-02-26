/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cost.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgumberi <mgumberi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 12:00:00 by mgumberi          #+#    #+#             */
/*   Updated: 2025/02/25 12:00:00 by mgumberi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	ft_abs(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}

void	calc_cost(t_stack **stack_a, t_stack **stack_b)
{
	t_stack	*tmp;
	int		size_a;
	int		size_b;

	tmp = *stack_b;
	size_a = stack_size(*stack_a);
	size_b = stack_size(*stack_b);
	while (tmp)
	{
		if (tmp->pos <= size_b / 2)
			tmp->cost_b = tmp->pos;
		else
			tmp->cost_b = -(size_b - tmp->pos);
		if (tmp->target_pos <= size_a / 2)
			tmp->cost_a = tmp->target_pos;
		else
			tmp->cost_a = -(size_a - tmp->target_pos);
		tmp = tmp->next;
	}
}

static int	total_cost(t_stack *node)
{
	return (ft_abs(node->cost_a) + ft_abs(node->cost_b));
}

void	do_cheapest_move(t_stack **stack_a, t_stack **stack_b)
{
	t_stack	*tmp;
	t_stack	*cheapest;
	int		best;

	tmp = *stack_b;
	cheapest = tmp;
	best = total_cost(tmp);
	while (tmp)
	{
		if (total_cost(tmp) < best)
		{
			best = total_cost(tmp);
			cheapest = tmp;
		}
		tmp = tmp->next;
	}
	do_move(stack_a, stack_b, cheapest->cost_a, cheapest->cost_b);
}
