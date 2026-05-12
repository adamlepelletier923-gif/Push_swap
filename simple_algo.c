/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_algo.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 08:16:22 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/12 15:24:13 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_pos(t_stack *a)
{
	int		pos;
	int		min_pos;
	int		min_val;
	t_stack	*tmp;

	pos = 1;
	min_pos = 0;
	min_val = a->value;
	tmp = a->next;
	while (tmp)
	{
		if (tmp->value < min_val)
		{
			min_val = tmp->value;
			min_pos = pos;
		}
		pos++;
		tmp = tmp->next;
	}
	return (min_pos);
}

static void	to_top(t_stack **a, int min_pos, int size, t_stats *stats)
{
	if (min_pos <= size / 2)
	{
		while (min_pos--)
			ra(a, 1, stats);
	}
	else
	{
		min_pos = size - min_pos;
		while (min_pos--)
			rra(a, 1, stats);
	}
}

void	sort_two(t_stack **a, t_stats *stats)
{
	if ((*a)->value > (*a)->next->value)
		sa(a, 1, stats);
}

void	sort_three(t_stack **a, t_stats *stats)
{
	int	top;
	int	mid;
	int	bot;

	top = (*a)->value;
	mid = (*a)->next->value;
	bot = (*a)->next->next->value;
	if (top > mid && top < bot)
		sa(a, 1, stats);
	else if (top > mid && mid > bot)
	{
		sa(a, 1, stats);
		rra(a, 1, stats);
	}
	else if (mid < bot && top > bot)
		ra(a, 1, stats);
	else if (mid > bot && top < bot)
	{
		sa(a, 1, stats);
		ra(a, 1, stats);
	}
	else if (top < mid && top > bot)
		rra(a, 1, stats);
}

void	sort_simple(t_stack **a, t_stack **b, t_stats *stats)
{
	int	size;
	int	min_pos;

	size = stack_size(*a);
	if (size > 1 && !is_sorted(*a))
	{
		if (size == 2)
			return (sort_two(a, stats));
		if (size == 3)
			return (sort_three(a, stats));
		while (size > 3)
		{
			min_pos = find_min_pos(*a);
			to_top(a, min_pos, size, stats);
			pb(a, b, stats);
			size--;
		}
		sort_three(a, stats);
		while (*b)
			pa(a, b, stats);
	}
}
