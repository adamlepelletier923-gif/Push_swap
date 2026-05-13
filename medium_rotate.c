/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_rotate.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajlidi <ajlidi@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 07:22:36 by ajlidi            #+#    #+#             */
/*   Updated: 2026/05/13 07:22:49 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// choisit entre ra et rra
void	choice(t_choice move, t_stack **a, t_stats *stats)
{
	if (move.position <= move.size / 2)
	{
		while ((*a)->index != move.index)
			ra(a, 1, stats);
	}
	else
	{
		while ((*a)->index != move.index)
			rra(a, 1, stats);
	}
}

// met un index en haut de la stack
void	on_top(int size, t_stack **a, int index, t_stats *stats)
{
	int			pos;
	t_choice	move;

	pos = position_in_stack(*a, index);
	if (pos == -1)
		return ;
	move.position = pos;
	move.size = size;
	move.index = index;
	choice(move, a, stats);
}
