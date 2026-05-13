/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotations.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:28:20 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/13 10:15:21 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_stack **a, int print, t_stats *stats)
{
	t_stack	*last;
	t_stack	*tmp;

	if (*a && (*a)->next)
	{
		last = *a;
		while (last->next)
			last = last->next;
		tmp = *a;
		*a = (*a)->next;
		tmp->next = NULL;
		last->next = tmp;
		if (print)
			(void)(!stats->bench && write(1, "ra\n", 3));
		stats->ra_count++;
		stats->total++;
	}
}

void	rb(t_stack **b, int print, t_stats *stats)
{
	t_stack	*last;
	t_stack	*tmp;

	if (*b && (*b)->next)
	{
		last = *b;
		while (last->next)
			last = last->next;
		tmp = *b;
		*b = (*b)->next;
		tmp->next = NULL;
		last->next = tmp;
		if (print)
			(void)(!stats->bench && write(1, "rb\n", 3));
		stats->rb_count++;
		stats->total++;
	}
}

void	rr(t_stack **a, t_stack **b, t_stats *stats)
{
	ra(a, 0, stats);
	rb(b, 0, stats);
	(void)(!stats->bench && write(1, "rr\n", 3));
	stats->rr_count++;
	stats->total++;
}
