/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vgaury <vgaury@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 06:27:16 by vgaury            #+#    #+#             */
/*   Updated: 2026/05/13 10:14:36 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_stack **a, t_stack **b, t_stats *stats)
{
	t_stack	*tmp;

	if (*b)
	{
		tmp = *b;
		*b = (*b)->next;
		tmp->next = *a;
		*a = tmp;
		(void)(!stats->bench && write(1, "pa\n", 3));
		stats->pa_count++;
		stats->total++;
	}
}

void	pb(t_stack **a, t_stack **b, t_stats *stats)
{
	t_stack	*tmp;

	if (*a)
	{
		tmp = *a;
		*a = (*a)->next;
		tmp->next = *b;
		*b = tmp;
		(void)(!stats->bench && write(1, "pb\n", 3));
		stats->pb_count++;
		stats->total++;
	}
}
