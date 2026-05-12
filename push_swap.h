/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:37:41 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/12 16:25:15 by vgaury           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <stddef.h>
# include <limits.h>
# include <stdio.h>

typedef struct s_stack
{
	struct s_stack	*next;
	int				value;
	int				index;
}	t_stack;

typedef enum e_strategy
{
        ADAPTIVE,
        SIMPLE,
        MEDIUM,
	COMPLEX
}       t_strategy;

typedef struct s_args
{
	int			*nums;
	int			count;
	t_strategy	strategy;
	int			bench;
}	t_args;

/* simple_algo.c */

void	sort_simple(t_stack **a, t_stack **b);

void	sort_two(t_stack **a);
void	sort_three(t_stack **a);

/* medium_algo.c */

void	sort_medium(t_stack **a, t_stack **b);

/* complexe_algo.c */

void	sort_complex(t_stack **a, t_stack **b);

/* push.c */

void	pa(t_stack **a, t_stack **b);
void	pb(t_stack **a, t_stack **b);

/* medium algo */
void	medium_sort(t_stack **a, t_stack **b);
/* swap.c */

void	sa(t_stack **a, int print);
void	sb(t_stack **b, int print);
void	ss(t_stack **a, t_stack **b);

/* rotations.c */

void	ra(t_stack **a, int print);
void	rb(t_stack **b, int print);
void	rr(t_stack **a, t_stack **b);

/* rrotations.c */

void	rra(t_stack **a, int print);
void	rrb(t_stack **b, int print);
void	rrr(t_stack **a, t_stack **b);

/* utils.c */

int		stack_size(t_stack *s);
int		is_sorted(t_stack *a);
int		ft_atoi(const char *nptr);

void	push_front(t_stack **s, int val);
void	free_stack(t_stack **s);

/* args_managment.c */

int		fill_nums(int argc, char **argv, t_args *args);

void	set_args_count(int argc, char **argv, t_args *args);

#endif
