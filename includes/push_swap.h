/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgumberi <mgumberi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 12:00:00 by mgumberi          #+#    #+#             */
/*   Updated: 2025/02/25 12:00:00 by mgumberi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "../libft/libft.h"
# include <limits.h>

typedef struct s_stack
{
	int				value;
	int				index;
	int				pos;
	int				target_pos;
	int				cost_a;
	int				cost_b;
	struct s_stack	*next;
}	t_stack;

/* parse.c */
t_stack	*parse_args(int argc, char **argv);

/* parse_utils.c */
long	ft_atol(const char *str);
int		is_valid_int_str(const char *str);

/* stack_init.c */
t_stack	*stack_new(int value);
void	stack_add_bottom(t_stack **stack, t_stack *new);

/* stack_utils.c */
int		stack_size(t_stack *stack);
int		is_sorted(t_stack *stack);
t_stack	*get_last(t_stack *stack);
int		get_min_pos(t_stack *stack);

/* swap.c */
void	sa(t_stack **stack_a);
void	sb(t_stack **stack_b);
void	ss(t_stack **stack_a, t_stack **stack_b);

/* push.c */
void	pa(t_stack **stack_a, t_stack **stack_b);
void	pb(t_stack **stack_b, t_stack **stack_a);

/* rotate.c */
void	ra(t_stack **stack_a);
void	rb(t_stack **stack_b);
void	rr(t_stack **stack_a, t_stack **stack_b);

/* reverse_rotate.c */
void	rra(t_stack **stack_a);
void	rrb(t_stack **stack_b);
void	rrr(t_stack **stack_a, t_stack **stack_b);

/* sort_small.c */
void	sort_two(t_stack **stack_a);
void	sort_three(t_stack **stack_a);
void	sort_small(t_stack **stack_a, t_stack **stack_b);

/* sort_big.c */
void	sort_big(t_stack **stack_a, t_stack **stack_b);

/* index.c */
void	assign_index(t_stack *stack_a, int size);

/* target.c */
void	get_target_pos(t_stack **stack_a, t_stack **stack_b);

/* cost.c */
void	calc_cost(t_stack **stack_a, t_stack **stack_b);

/* move.c */
void	do_cheapest_move(t_stack **stack_a, t_stack **stack_b);
void	do_move(t_stack **stack_a, t_stack **stack_b, int cost_a, int cost_b);

/* free.c */
void	free_stack(t_stack **stack);
void	error_exit(t_stack **stack_a, t_stack **stack_b);

#endif
