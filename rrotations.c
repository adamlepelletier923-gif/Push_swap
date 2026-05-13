/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rrotations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:27:39 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/13 10:15:53 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_stack **a, int print, t_stats *stats)
{
	t_stack	*last;
	t_stack	*prev;

	if (*a && (*a)->next)
	{
		last = *a;
		prev = NULL;
		while (last->next)
		{
			prev = last;
			last = last->next;
		}
		prev->next = NULL;
		last->next = *a;
		*a = last;
		if (print)
			(void)(!stats->bench && write(1, "rra\n", 4));
		stats->rra_count++;
		stats->total++;
	}
}

void	rrb(t_stack **b, int print, t_stats *stats)
{
	t_stack	*last;
	t_stack	*prev;

	if (*b && (*b)->next)
	{
		last = *b;
		prev = NULL;
		while (last->next)
		{
			prev = last;
			last = last->next;
		}
		prev->next = NULL;
		last->next = *b;
		*b = last;
		if (print)
			(void)(!stats->bench && write(1, "rrb\n", 4));
		stats->rrb_count++;
		stats->total++;
	}
}

void	rrr(t_stack **a, t_stack **b, t_stats *stats)
{
	rra(a, 0, stats);
	rrb(b, 0, stats);
	(void)(!stats->bench && write(1, "rrr\n", 4));
	stats->rrr_count++;
	stats->total++;
}
