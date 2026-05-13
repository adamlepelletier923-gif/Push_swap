/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:26:46 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/13 10:14:59 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_stack **a, int print, t_stats *stats)
{
	t_stack	*first;
	t_stack	*second;

	if (*a && (*a)->next)
	{
		first = *a;
		second = (*a)->next;
		first->next = second->next;
		second->next = first;
		*a = second;
		if (print)
			(void)(!stats->bench && write(1, "sa\n", 3));
		stats->sa_count++;
		stats->total++;
	}
}

void	sb(t_stack **b, int print, t_stats *stats)
{
	t_stack	*first;
	t_stack	*second;

	if (*b && (*b)->next)
	{
		first = *b;
		second = (*b)->next;
		first->next = second->next;
		second->next = first;
		*b = second;
		if (print)
			(void)(!stats->bench && write(1, "sb\n", 3));
		stats->sb_count++;
		stats->total++;
	}
}

void	ss(t_stack **a, t_stack **b, t_stats *stats)
{
	sa(a, 0, stats);
	sb(b, 0, stats);
	(void)(!stats->bench && write(1, "ss\n", 3));
	stats->ss_count++;
	stats->total++;
}
