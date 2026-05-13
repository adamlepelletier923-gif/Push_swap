/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_push.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajlidi <ajlidi@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 07:23:17 by ajlidi            #+#    #+#             */
/*   Updated: 2026/05/13 07:23:28 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// pousse les chunks dans b
void	pushb(t_stack **a, t_stack **b, t_chunk chunk, t_stats *stats)
{
	int	count;
	int	middle;

	count = chunk.end - chunk.start + 1;
	middle = (chunk.start + chunk.end) / 2;
	while (*a && count > 0)
	{
		if ((*a)->index >= chunk.start && (*a)->index <= chunk.end)
		{
			pb(a, b, stats);
			if (*b && (*b)->index < middle)
				rb(b, 1, stats);
			count--;
		}
		else
			ra(a, 1, stats);
	}
}

// remet les elements dans a
void	pusha(t_stack **a, t_stack **b, t_stats *stats)
{
	int	max;
	int	size;

	while (*b)
	{
		size = stack_size(*b);
		max = biggest_index(*b);
		on_top(size, b, max, stats);
		pa(a, b, stats);
	}
}
