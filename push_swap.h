/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:37:41 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/11 10:36:53 by vgaury           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <unistd.h>
# include <stdlib.h>

typedef struct s_stack
{
	int		value;
	int		index;
	struct s_stack	*next;
}	t_stack;

/* simple_algo */

void	sort_simple(t_stack **a, t_stack **b);

void	to_top(t_stack **a, int min_pos, int size);
void	sort_two(t_stack **a);
void	sort_three(t_stack **a);

/* complexe_algo */

void    sort_complex(t_stack **a, t_stack **b);

/* swap.c */

void	sa(t_stack **a, int print);
void	sb(t_stack **b, int print);
void	ss(t_stack **a, t_stack **b);

/* push.c */

void	pa(t_stack **a, t_stack **b);
void	pb(t_stack **a, t_stack **b);

/* rotation.c */

void	ra(t_stack **a, int print);
void	rb(t_stack **b, int print);
void	rr(t_stack **a, t_stack **b);

/* rrotation.c */

void	rra(t_stack **a, int print);
void	rrb(t_stack **b, int print);
void	rrr(t_stack **a, t_stack **b);

/* utils.c */

int		stack_size(t_stack *s);
int		is_sorted(t_stack *a);
int		ft_atoi(const char *nptr);

void	push_front(t_stack **s, int val);
void	free_stack(t_stack **s);

#endif
