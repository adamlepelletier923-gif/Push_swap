/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_algo.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajlidi <ajlidi@learner.42.tech>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 07:43:41 by ajlidi            #+#    #+#             */
/*   Updated: 2026/05/13 08:55:36 by ajlidi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

// attribue les index tries
static void	normalisation(t_stack *a)
{
	t_stack	*tmp;
	t_stack	*compare;
	int		compteur;

	tmp = a;
	while (tmp)
	{
		compteur = 0;
		compare = a;
		while (compare)
		{
			if (compare->value < tmp->value)
				compteur++;
			compare = compare->next;
		}
		tmp->index = compteur;
		tmp = tmp->next;
	}
}

// algo principal medium
void	sort_medium(t_stack **a, t_stack **b, t_stats *stats)
{
	int		chunk_count;
	int		chunk_size;
	int		start;

	int (end);
	int (i);
	t_chunk (chunk);
	int (size) = stack_size(*a);
	normalisation(*a);
	calcul(size, &chunk_count, &chunk_size);
	start = 0;
	end = chunk_size - 1;
	i = 0;
	while (i < chunk_count)
	{
		if (i == chunk_count - 1)
			end = size - 1;
		chunk.start = start;
		chunk.end = end;
		pushb(a, b, chunk, stats);
		start += chunk_size;
		end += chunk_size;
		i++;
	}
	pusha(a, b, stats);
}
